#include <iostream>
#include "CServer.h"
#include <csignal>
#include <thread>
#include <mutex>
#include <condition_variable>
#include "AsioIOServicePool.h"
#include "AsioThreadPool.h"
using namespace std;
bool bstop= false;

int main(int argc, char *argv[])
{
	try
	{
		auto pool = AsioThreadPool::GetInstance();
		boost::asio::io_context io_context;
		boost::asio::signal_set signals(io_context, SIGINT, SIGTERM);
		signals.async_wait([&io_context,pool](auto, auto) {
            io_context.stop();
            pool->Stop();
            });
		CServer s(io_context, 8080);
		io_context.run();
	}
	catch (const std::exception &e)
	{
		std::cerr << "Exception: " << e.what() << '\n';
	}

	return 0;
}

// int main(int argc, char *argv[])
// {
// 	try
// 	{
// 		auto pool = AsioIOServicePool::GetInstance();
// 		boost::asio::io_context io_context;
// 		boost::asio::signal_set signals(io_context, SIGINT, SIGTERM);
// 		signals.async_wait([&io_context,pool](auto, auto) {
//             io_context.stop();
//             pool->Stop();
//             });
// 		CServer s(io_context, 8080);
// 		io_context.run();
// 	}
// 	catch (const std::exception &e)
// 	{
// 		std::cerr << "Exception: " << e.what() << '\n';
// 	}

// 	return 0;
// }

// int main(int argc, char *argv[])
// {
// 	try
// 	{
// 		boost::asio::io_context io_context;
// 		boost::asio::signal_set signals(io_context, SIGINT, SIGTERM);
// 		signals.async_wait([&io_context](auto, auto)
// 						   { io_context.stop(); });
// 		CServer s(io_context, 8080);
// 		io_context.run();
// 	}
// 	catch (const std::exception &e)
// 	{
// 		std::cerr << "Exception: " << e.what() << '\n';
// 	}

// 	return 0;
// }

// bool bstop = false;
// std::condition_variable cond_quit;
// std::mutex mutex_quit;

// void sig_handler(int sig)
// {
// 	if (sig == SIGINT || sig == SIGTERM)
// 	{
// 		std::unique_lock<std::mutex> lock_quit(mutex_quit);
// 		bstop = true;
// 		cond_quit.notify_one();
// 	}
// }

// int main()
// {
// 	try
// 	{
// 		boost::asio::io_context io_context;
// 		std::thread net_work_thread(
// 			[&io_context]
// 			{
// 			CServer s(io_context,8080);
// 			io_context.run(); });
// 		signal(SIGINT,sig_handler);
// 		signal(SIGTERM,sig_handler);

// 		while (!bstop)
// 		{
// 			std::unique_lock<std::mutex> lock_quit(mutex_quit);
// 			cond_quit.wait(lock_quit);
// 		}

// 		io_context.stop();
// 		net_work_thread.join();
// 	}
// 	catch (std::exception &e)
// 	{
// 		std::cerr << "Exception: " << e.what() << endl;
// 	}
// 	boost::asio::io_context io_context;
// }