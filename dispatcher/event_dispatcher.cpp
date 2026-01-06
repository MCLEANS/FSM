#include <event_dispatcher.h>

FSMEventDispatcher* FSMEventDispatcher::get_instance()
{
    static FSMEventDispatcher event_dispatcher;
    return &event_dispatcher;
}

void FSMEventDispatcher::subscribe(unsigned int signal, FStateMachine* fsm)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto& list = m_subscribers[signal];
    if (std::find(list.begin(), list.end(), fsm) == list.end())
        list.push_back(fsm);
}

void FSMEventDispatcher::unsubscribe(unsigned int signal, FStateMachine* fsm)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto& list = m_subscribers[signal];
    list.erase(std::remove(list.begin(), list.end(), fsm), list.end());
}

void FSMEventDispatcher::dispatch(FSMEventPtr ev)
{
    std::lock_guard<std::mutex> lock(m_mutex);

    auto it = m_subscribers.find(ev->sig);
    if (it == m_subscribers.end())
        return;

    for (auto* fsm : it->second) {
        fsm->post_event(ev);  // fan-out
    }
}