#include "dxut.h"

static unsigned long __stdcall ThreadStart(void* context)
{
    return static_cast<Thread*>(context)->ThreadProc();
}

Thread::Thread()
{
    m_hThread = 0;
    m_threadId = 0;
    m_running = false;
}

Thread::~Thread()
{
    End();
}

unsigned long Thread::ThreadProc()
{
    return 0;
}

void Thread::Begin()
{
    if (m_hThread)
        End();
    m_running = true;
    m_hThread = CreateThread(0, 0, ThreadStart, this, 0, &m_threadId);
}

void Thread::End()
{
    if (m_hThread)
    {
        m_running = false;
        WaitForSingleObject(m_hThread, INFINITE);
        CloseHandle(m_hThread);
        m_hThread = 0;
    }
}

bool Thread::IsRunning() const
{
    return m_running;
}
