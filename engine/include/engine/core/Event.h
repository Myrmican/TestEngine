#pragma once

#include <functional>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

namespace Engine {

	class EventConnection {
		std::function<void()> m_disconnectFn;
	public:
		EventConnection() = default;
		explicit EventConnection(std::function<void()> fn)
			: m_disconnectFn(std::move(fn)) {
		}

		bool isValid() const {
			return m_disconnectFn != nullptr;
		}

		void disconnect() {
			if (m_disconnectFn) {
				m_disconnectFn();
				m_disconnectFn = nullptr;
			}
		}
	};

	template <typename... Args>
	class Event {
	public:
		using Callback = std::function<bool(Args...)>;

		template <typename Func>
		EventConnection connect(Func&& callback) {
			size_t id = m_nextId++;

			if constexpr (std::is_void_v<std::invoke_result_t<Func, Args...>>) {
				m_callbacks.emplace_back(id, [cb = std::forward<Func>(callback)](Args... args) -> bool {
					cb(std::forward<Args>(args)...);
					return true; //Void listeners never cancel
					});
			} else {
				m_callbacks.emplace_back(id, std::forward<Func>(callback));
			}

			return EventConnection([this, id]() {
				this->disconnect(id);
				});
		}

		template <typename Func>
		EventConnection once(Func&& callback) {

		}

		void disconnect(size_t id) {
			auto it = std::remove_if(m_callbacks.begin(), m_callbacks.end(),
				[id](const auto& entry) { return entry.first == id; });
			m_callbacks.erase(it, m_callbacks.end());
		}

		void disconnectAll() {
			m_callbacks.clear();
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