//
// Created by ANDREY KLADOV on 23/05/2025.
//

#pragma once

#include <functional>
#include <vector>
#include "Archetype.hpp"

namespace ECS {
    class ArchetypeStoreChangeNotifier final {
    public:
        using ArchetypeCallback = std::function<void(const Archetype *)>;
        using CallbackId = size_t;

        ArchetypeStoreChangeNotifier() {
            addEventSubscribers.reserve(100);
            updateEventSubscribers.reserve(100);
        }

        CallbackId subscribeToAdd(const ArchetypeCallback &callback) {
            CallbackId id = nextId++;
            addEventSubscribers.push_back({id, callback});
            return id;
        }

        CallbackId subscribeToUpdate(const ArchetypeCallback &callback) {
            CallbackId id = nextId++;
            updateEventSubscribers.push_back({id, callback});
            return id;
        }

        void unsubscribeFromAdd(const CallbackId id) {
            for (auto& sub : addEventSubscribers) {
                if (sub.id == id) {
                    sub.callback = nullptr;
                    break;
                }
            }
        }

        void unsubscribeFromUpdate(const CallbackId id) {
            for (auto& sub : updateEventSubscribers) {
                if (sub.id == id) {
                    sub.callback = nullptr;
                    break;
                }
            }
        }

    private:
        struct CallbackEntry {
            CallbackId id;
            ArchetypeCallback callback;
        };

        std::vector<CallbackEntry> addEventSubscribers;
        std::vector<CallbackEntry> updateEventSubscribers;
        CallbackId nextId = 0;

        void notifyAdd(const Archetype *archetype) const {
            for (size_t i = 0; i < addEventSubscribers.size(); ++i) {
                if (addEventSubscribers[i].callback) {
                    addEventSubscribers[i].callback(archetype);
                }
            }
        }

        void notifyUpdate(const Archetype *archetype) const {
            for (size_t i = 0; i < updateEventSubscribers.size(); ++i) {
                if (updateEventSubscribers[i].callback) {
                    updateEventSubscribers[i].callback(archetype);
                }
            }
        }

        friend class ArchetypeStore;
    };
}