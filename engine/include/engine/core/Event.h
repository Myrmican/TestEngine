#pragma once

#include <functional>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

namespace Engine {

	template <typename... Args>
	class Event {
	public:
		using Callback = std::function<bool(Args...)>;

		struct Connection {
			Event* event = nullptr;
			size_t id = 0;

			void disconnect() {
				if (!event) return;
				event->disconnect(id);
				event = nullptr;
			}
		};

		template <typename Func>
		Connection connect(Func&& callback) {
			size_t id = m_nextId++;

			if constexpr (std::is_void_v<std::invoke_result_t<Func, Args...>>) {
				m_callbacks.emplace_back(id, [cb = std::forward<Func>(callback)](Args... args) -> bool {
					cb(std::forward<Args>(args)...);
					return true; //Void listeners never cancel
					});
			} else {
				m_callbacks.emplace_back(id, std::forward<Func>(callback));
			}

			return Connection{ this, id };
		}

		void disconnect(size_t id) {
			auto it = std::remove_if(m_callbacks.begin(), m_callbacks.end(),
				[id](const auto& entry) { return entry.first == id; });
			m_callbacks.erase(it, m_callbacks.end());
		}

		bool call(Args... args) const {
			auto callbacksCopy = m_callbacks;
			for (const auto& [id, callback] : callbacksCopy) {
				if (callback && !callback(args...)) {
					return false; //Stop running remaining listeners since the event was cancelled
				}
			}
			return true;
		}

	private:
		size_t m_nextId = 0;
		std::vector<std::pair<size_t, Callback>> m_callbacks;
	};

}