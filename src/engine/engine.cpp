#include "engine/engine.h"
#include <algorithm>
#include <cmath>
namespace soundemote::fmd
{
int debugLevel{0};
Engine::Engine() { reset(); }
Engine::~Engine() = default;
void Engine::reset()
{
    scopeIndex = scopeDecimation = 0;
    scopeBuffer.fill(0);
    for (unsigned ch = 0; ch < 2; ++ch)
        filters[ch].reset((unsigned)patch.fmd.seed.value, ch);
    lastSeed = (int)patch.fmd.seed.value;
    frequencyFollower.reset();
    amplitudeFollower.reset();
    for (auto &c : clippers)
        c.reset();
    for (auto &x : dryHistory)
        x = 0.;
    for (auto &x : clipHistory)
        x = 0.;
}
void Engine::setSampleRate(double sr)
{
    sampleRate = sr;
    sampleRateInv = 1 / sr;
    for (auto &[id, p] : patch.paramMap)
    {
        p->lag.setRateInMilliseconds(5., sr, 1.);
        p->lag.snapTo(p->value);
    }
    paramLagSet.removeAll();
    reset();
    audioToUi.push({AudioToUIMsg::SEND_SAMPLE_RATE, 0, (float)sr});
}
bool Engine::isIdle() const { return false; } // feedback can self-oscillate without input
void Engine::process(const clap_output_events_t *q) { process(q, nullptr, 0, 0); }
void Engine::process(const clap_output_events_t *q, const float *const *input, uint32_t channels,
                     uint32_t frames)
{
    processUIQueue(q);
    if (!audioRunning)
    {
        memset(output, 0, sizeof(output));
        return;
    }
    for (auto it = paramLagSet.begin(); it != paramLagSet.end();)
    {
        it->lag.process();
        it->value = it->lag.v;
        if (!it->lag.isActive())
            it = paramLagSet.erase(it);
        else
            ++it;
    }
    lagHandler.process();
    auto &p = patch.fmd;
    if (lastSeed != (int)p.seed.value)
    {
        lastSeed = (int)p.seed.value;
        for (unsigned ch = 0; ch < 2; ++ch)
            filters[ch].setSeed((unsigned)lastSeed, ch);
    }
    double detector = 0.;
    if (input && frames)
        for (unsigned ch = 0; ch < std::min(channels, 2u); ++ch)
            if (input[ch] && std::isfinite(input[ch][0]))
                detector = std::max(detector, std::abs((double)input[ch][0]));
    double fEnv = frequencyFollower.sample(detector, p.freqAttack.value, p.freqHold.value,
                                           p.freqDecay.value, sampleRate);
    double aEnv = amplitudeFollower.sample(detector, p.ampAttack.value, p.ampHold.value,
                                           p.ampDecay.value, sampleRate);
    double cutoff = std::clamp((double)p.frequency.value + fEnv * p.freqDepth.value, 0., 1.);
    double gain = std::clamp((double)p.amplitude.value + aEnv * p.ampDepth.value, 0., 2.);
    for (unsigned ch = 0; ch < 2; ++ch)
    {
        const auto source = ch < channels ? ch : 0;
        double dry = input && channels && input[source] && frames ? input[source][0] : 0.;
        if (!std::isfinite(dry))
            dry = 0.;
        double wet = filters[ch].sample(dry * p.drive.value, cutoff, p.resonance.value,
                                        p.chaos.value, (int)p.mode.value, sampleRate);
        if (p.aa.value > 0)
            wet = clippers[ch].sample(wet, p.clipDrive.value, p.threshold.value, p.knee.value,
                                      (int)p.aa.value - 1);
        // Constant one-sample latency. ADAA1 adds half a sample; ADAA2 adds one.
        double aligned = wet;
        if (p.aa.value < 2)
            aligned = clipHistory[ch];
        else if (p.aa.value < 3)
            aligned = .5 * (wet + clipHistory[ch]);
        clipHistory[ch] = wet;
        double alignedDry = dryHistory[ch];
        dryHistory[ch] = dry;
        double value = (alignedDry + (aligned - alignedDry) * p.mix.value) * gain;
        if (!std::isfinite(value))
        {
            filters[ch].reset((unsigned)lastSeed, ch);
            value = 0.;
        }
        output[ch][0] = (float)value;
    }
    if (isEditorAttached.load(std::memory_order_relaxed))
    {
        if (++scopeDecimation >= std::max(1u, (unsigned)(sampleRate / 7680.)))
        {
            scopeDecimation = 0;
            scopeBuffer[scopeIndex++] = .5f * (output[0][0] + output[1][0]);
            if (scopeIndex == scopeBuffer.size())
            {
                AudioToUIMsg message{AudioToUIMsg::SCOPE};
                std::copy(scopeBuffer.begin(), scopeBuffer.end(), message.scope);
                audioToUi.push(message);
                scopeIndex = 0;
            }
        }
    }
}
void Engine::processUIQueue(const clap_output_events_t *outq)
{
    bool didRefresh{false};
    if (doFullRefresh)
    {
        pushFullUIRefresh();
        doFullRefresh = false;
        didRefresh = true;
    }
    auto uiM = mainToAudio.pop();
    while (uiM.has_value())
    {
        switch (uiM->action)
        {
        case MainToAudioMsg::REQUEST_REFRESH:
        {
            if (!didRefresh)
            {
                // don't do it twice in one process obvs
                pushFullUIRefresh();
            }
        }
        break;
        case MainToAudioMsg::SET_PARAM_WITHOUT_NOTIFYING:
        case MainToAudioMsg::SET_PARAM:
        {
            bool notify = uiM->action == MainToAudioMsg::SET_PARAM;

            auto found = patch.paramMap.find(uiM->paramId);
            if (found == patch.paramMap.end() || !std::isfinite(uiM->value))
                break;
            auto dest = found->second;
            uiM->value = std::clamp(uiM->value, dest->meta.minVal, dest->meta.maxVal);
            if (dest->meta.type != md_t::FLOAT)
                uiM->value = std::round(uiM->value);
            if (notify)
            {
                if (beginEndParamGestureCount == 0)
                {
                    SQLOG("Non-begin/end bound param edit for '" << dest->meta.name << "'");
                }
                if (dest->meta.type == md_t::FLOAT)
                    lagHandler.setNewDestination(&(dest->value), uiM->value);
                else
                    dest->value = uiM->value;

                clap_event_param_value_t p;
                p.header.size = sizeof(clap_event_param_value_t);
                p.header.time = 0;
                p.header.space_id = CLAP_CORE_EVENT_SPACE_ID;
                p.header.type = CLAP_EVENT_PARAM_VALUE;
                p.header.flags = 0;
                p.param_id = uiM->paramId;
                p.cookie = dest;

                p.note_id = -1;
                p.port_index = -1;
                p.channel = -1;
                p.key = -1;

                p.value = uiM->value;

                outq->try_push(outq, &p.header);
            }
            else
            {
                dest->value = uiM->value;
            }

            // Side Effects and Ad Hoc Features go here

            auto d = patch.dirty;
            if (!d)
            {
                patch.dirty = true;
                audioToUi.push({AudioToUIMsg::SET_PATCH_DIRTY_STATE, patch.dirty});
            }
        }
        break;
        case MainToAudioMsg::BEGIN_EDIT:
        case MainToAudioMsg::END_EDIT:
        {
            if (uiM->action == MainToAudioMsg::BEGIN_EDIT)
            {
                beginEndParamGestureCount++;
            }
            else
            {
                beginEndParamGestureCount--;
            }
            clap_event_param_gesture_t p;
            p.header.size = sizeof(clap_event_param_gesture_t);
            p.header.time = 0;
            p.header.space_id = CLAP_CORE_EVENT_SPACE_ID;
            p.header.type = uiM->action == MainToAudioMsg::BEGIN_EDIT
                                ? CLAP_EVENT_PARAM_GESTURE_BEGIN
                                : CLAP_EVENT_PARAM_GESTURE_END;
            p.header.flags = 0;
            p.param_id = uiM->paramId;

            outq->try_push(outq, &p.header);
        }
        break;
        case MainToAudioMsg::STOP_AUDIO:
        {
            if (lagHandler.active)
                lagHandler.instantlySnap();
            audioRunning = false;
        }
        break;
        case MainToAudioMsg::START_AUDIO:
        {
            audioRunning = true;
        }
        break;
        case MainToAudioMsg::SEND_PATCH_NAME:
        {
            memset(patch.name, 0, sizeof(patch.name));
            strncpy(patch.name, uiM->uiManagedPointer, 255);
            audioToUi.push({AudioToUIMsg::SET_PATCH_NAME, 0, 0, 0, patch.name});
        }
        break;
        case MainToAudioMsg::SEND_PATCH_IS_CLEAN:
        {
            patch.dirty = false;
            audioToUi.push({AudioToUIMsg::SET_PATCH_DIRTY_STATE, patch.dirty});
        }
        break;
        case MainToAudioMsg::SEND_POST_LOAD:
        {
            postLoad();
        }
        break;
        case MainToAudioMsg::SEND_PREP_FOR_STREAM:
        {
            prepForStream();
        }
        break;
        case MainToAudioMsg::SEND_REQUEST_RESCAN:
        {
            onMainRescanParams = true;
            audioToUi.push({AudioToUIMsg::DO_PARAM_RESCAN});
            clapHost->request_callback(clapHost);
        }
        break;
        case MainToAudioMsg::EDITOR_ATTACH_DETATCH:
        {
            const bool attached = uiM->paramId != 0;
            isEditorAttached.store(attached, std::memory_order_relaxed);
            if (attached)
            {
                onMainRescanInfo = true;
                clapHost->request_callback(clapHost);
            }
        }
        break;
        }
        uiM = mainToAudio.pop();
    }
}

void Engine::handleParamValue(Param *p, uint32_t pid, float value)
{
    auto found = patch.paramMap.find(pid);
    if (found == patch.paramMap.end() || !std::isfinite(value))
        return;
    p = found->second;
    value = std::clamp(value, p->meta.minVal, p->meta.maxVal);
    if (p->meta.type == md_t::FLOAT)
    {
        p->lag.setTarget(value);
        paramLagSet.addToActive(p);
    }
    else
    {
        value = std::round(value);
        p->value = value;
    }

    AudioToUIMsg au = {AudioToUIMsg::UPDATE_PARAM, pid, value};
    audioToUi.push(au);
}

void Engine::pushFullUIRefresh()
{
    for (const auto *p : patch.params)
    {
        AudioToUIMsg au = {AudioToUIMsg::UPDATE_PARAM, p->meta.id, p->value};
        audioToUi.push(au);
    }
    audioToUi.push({AudioToUIMsg::SET_PATCH_NAME, 0, 0, 0, patch.name});
    audioToUi.push({AudioToUIMsg::SET_PATCH_DIRTY_STATE, patch.dirty});
    audioToUi.push({AudioToUIMsg::SEND_SAMPLE_RATE, 0, (float)sampleRate});
}

void Engine::onMainThread()
{
    bool ex{true}, re{false};
    if (onMainRescanParams.compare_exchange_strong(ex, re))
    {
        auto pe = static_cast<const clap_host_params_t *>(
            clapHost->get_extension(clapHost, CLAP_EXT_PARAMS));
        if (pe)
        {
            pe->rescan(clapHost, CLAP_PARAM_RESCAN_VALUES | CLAP_PARAM_RESCAN_TEXT);
        }
    }
    ex = true;
    re = false;
    if (onMainRescanInfo.compare_exchange_strong(ex, re))
    {
        auto pe = static_cast<const clap_host_params_t *>(
            clapHost->get_extension(clapHost, CLAP_EXT_PARAMS));
        if (pe)
            pe->rescan(clapHost, CLAP_PARAM_RESCAN_INFO | CLAP_PARAM_RESCAN_VALUES);
    }
}

} // namespace soundemote::fmd
