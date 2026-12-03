#include <clap/clap.h>
#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <vector>

static void require(bool ok, const char *text)
{
    if (!ok)
        throw std::runtime_error(text);
}
static uint32_t emptySize(const clap_input_events_t *) { return 0; }
static const clap_event_header_t *emptyGet(const clap_input_events_t *, uint32_t)
{
    return nullptr;
}
static bool push(const clap_output_events_t *, const clap_event_header_t *) { return true; }
static clap_input_events_t empty{nullptr, emptySize, emptyGet};
static clap_output_events_t outputEvents{nullptr, push};
static void setParam(const clap_plugin_t *plugin, const clap_plugin_params_t *params, clap_id id,
                     double value)
{
    clap_event_param_value_t event{};
    event.header = {sizeof(event), 0, CLAP_CORE_EVENT_SPACE_ID, CLAP_EVENT_PARAM_VALUE, 0};
    event.param_id = id;
    event.value = value;
    event.note_id = -1;
    event.port_index = -1;
    event.channel = -1;
    event.key = -1;
    clap_input_events_t events{
        &event, [](const clap_input_events_t *) -> uint32_t { return 1; },
        [](const clap_input_events_t *list, uint32_t) -> const clap_event_header_t *
        { return &static_cast<clap_event_param_value_t *>(list->ctx)->header; }};
    params->flush(plugin, &events, &outputEvents);
}
static const void *extension(const clap_host_t *, const char *) { return nullptr; }
static void request(const clap_host_t *) {}
static clap_host_t host{CLAP_VERSION, nullptr,   "Flower Child test host", "Soundemote", "",
                        "1",          extension, request,         request,      request};
struct State
{
    std::vector<uint8_t> bytes;
    size_t pos = 0;
};
static int64_t write(const clap_ostream_t *s, const void *data, uint64_t count)
{
    auto &m = *static_cast<State *>(s->ctx);
    auto *p = static_cast<const uint8_t *>(data);
    m.bytes.insert(m.bytes.end(), p, p + count);
    return (int64_t)count;
}
static int64_t read(const clap_istream_t *s, void *data, uint64_t count)
{
    auto &m = *static_cast<State *>(s->ctx);
    auto n = std::min<size_t>((size_t)count, m.bytes.size() - m.pos);
    std::memcpy(data, m.bytes.data() + m.pos, n);
    m.pos += n;
    return (int64_t)n;
}
static std::vector<float> render(const clap_plugin_t *p, const std::vector<unsigned> &sizes)
{
    std::vector<float> result;
    unsigned index = 0;
    for (auto n : sizes)
    {
        std::vector<float> left(n), right(n), ol(n), orr(n);
        for (unsigned i = 0; i < n; ++i)
        {
            left[i] = .3f * std::sin((index + i) * .13f);
            right[i] = .2f * std::cos((index + i) * .17f);
        }
        float *in[]{left.data(), right.data()};
        float *out[]{ol.data(), orr.data()};
        clap_audio_buffer_t ib{}, ob{};
        ib.data32 = in;
        ib.channel_count = 2;
        ob.data32 = out;
        ob.channel_count = 2;
        clap_process_t process{};
        process.steady_time = index;
        process.frames_count = n;
        process.audio_inputs = &ib;
        process.audio_inputs_count = 1;
        process.audio_outputs = &ob;
        process.audio_outputs_count = 1;
        process.in_events = &empty;
        process.out_events = &outputEvents;
        require(p->process(p, &process) != CLAP_PROCESS_ERROR, "process error");
        for (unsigned i = 0; i < n; ++i)
        {
            require(std::isfinite(ol[i]) && std::isfinite(orr[i]), "non-finite audio");
            result.push_back(ol[i]);
            result.push_back(orr[i]);
        }
        index += n;
    }
    return result;
}
int main(int argc, char **argv)
{
    try
    {
        require(argc == 2, "plugin path required");
        auto module = LoadLibraryA(argv[1]);
        require(module != nullptr, "cannot load plugin");
        auto *entry =
            reinterpret_cast<const clap_plugin_entry_t *>(GetProcAddress(module, "clap_entry"));
        require(entry && entry->init(argv[1]), "entry init");
        auto *factory =
            static_cast<const clap_plugin_factory_t *>(entry->get_factory(CLAP_PLUGIN_FACTORY_ID));
        require(factory && factory->get_plugin_count(factory) == 1, "factory count");
        auto *d = factory->get_plugin_descriptor(factory, 0);
        require(!std::strcmp(d->id, "org.soundemote.flower-child-filter"), "identity");
        auto *p = factory->create_plugin(factory, &host, d->id);
        require(p && p->init(p), "plugin init");
        auto *params =
            static_cast<const clap_plugin_params_t *>(p->get_extension(p, CLAP_EXT_PARAMS));
        require(params && params->count(p) == 20, "parameter count");
        for (unsigned i = 0; i < params->count(p); ++i)
        {
            clap_param_info_t info{};
            require(params->get_info(p, i, &info), "parameter info");
            double v = 0;
            require(params->get_value(p, info.id, &v), "parameter value");
            require(v >= info.min_value && v <= info.max_value, "default range");
        }
        auto *latency =
            static_cast<const clap_plugin_latency_t *>(p->get_extension(p, CLAP_EXT_LATENCY));
        require(latency && latency->get(p) == 1, "latency");
        require(p->activate(p, 48000, 1, 4096) && p->start_processing(p), "activate");
        auto whole = render(p, {4096});
        p->reset(p);
        std::vector<unsigned> chunks;
        unsigned sum = 0;
        for (unsigned i = 0; sum < 4096; ++i)
        {
            unsigned n = std::min(4096 - sum, 1 + (i * 37) % 129);
            chunks.push_back(n);
            sum += n;
        }
        auto split = render(p, chunks);
        require(whole == split, "host buffer boundaries change audio");
        setParam(p, params, 515, .7); // active cutoff envelope
        render(p, {4096});
        p->reset(p);
        whole = render(p, {4096});
        p->reset(p);
        require(whole == render(p, chunks), "envelope timing depends on host buffers");
        p->stop_processing(p);
        p->deactivate(p);
        setParam(p, params, 506, 7);
        auto *state = static_cast<const clap_plugin_state_t *>(p->get_extension(p, CLAP_EXT_STATE));
        require(state != nullptr, "state extension");
        State memory;
        clap_ostream_t os{&memory, write};
        require(state->save(p, &os) && !memory.bytes.empty(), "state save");
        setParam(p, params, 506, 8);
        clap_istream_t is{&memory, read};
        require(state->load(p, &is), "state load");
        params->flush(p, &empty, &outputEvents);
        double recalled = 0;
        require(params->get_value(p, 506, &recalled) && recalled == 7,
                "non-default state did not recall");
        p->destroy(p);
        entry->deinit();
        FreeLibrary(module);
        std::cout << "CLAP identity, parameters, latency, irregular buffers, reset and state "
                     "round-trip passed\n";
        return 0;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
