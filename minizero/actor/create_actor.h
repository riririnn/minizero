#pragma once

#include "base_actor.h"
#include "configuration.h"
#include "zero_actor.h"
#include <memory>

namespace minizero::actor {

// The node pool of one search, for self-play and the console alike: each simulation expands
// one leaf, which takes one node per legal action (mcts.cpp), so a per-position cap far below
// the full action size is enough for games with large action spaces (shogi: 11259 actions but
// at most 593 known legal moves per position). Tree::allocateNodes stops if it runs out.
inline uint64_t getTreeNodeSize(const std::shared_ptr<network::Network>& network)
{
    uint64_t max_children = config::actor_mcts_tree_max_children > 0
                                ? static_cast<uint64_t>(config::actor_mcts_tree_max_children)
                                : static_cast<uint64_t>(network->getActionSize());
    return static_cast<uint64_t>(config::actor_num_simulation + 1) * max_children;
}

inline std::shared_ptr<actor::BaseActor> createActor(uint64_t tree_node_size, const std::shared_ptr<network::Network>& network)
{
    auto actor = std::make_shared<ZeroActor>(tree_node_size);
    actor->setNetwork(network);
    actor->reset();
    return actor;

    assert(false);
    return nullptr;
}

} // namespace minizero::actor
