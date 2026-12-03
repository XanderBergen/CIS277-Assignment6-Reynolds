#include "RoomDictionary.h"

RoomDictionary::RoomDictionary(std::size_t bucketCount)
    : buckets_(bucketCount)
{
}

// Calculate the home bucket using the fixed capacity.
std::size_t RoomDictionary::indexFor(unsigned key) const
{
    return key % bucketCount();
}

bool RoomDictionary::put(unsigned key, const std::string& value)
{
    auto& bucket = buckets_[indexFor(key)];
    for (auto& entry : bucket)
    {
        if (entry.first == key)
        {
            entry.second = value;
            return false;
        }
    }
    // A different key in this bucket is a collision, not a duplicate.
    bucket.emplace_back(key, value);
    ++entryCount_;
    return true;
}

std::optional<std::string> RoomDictionary::find(unsigned key) const
{
    const auto& bucket = buckets_[indexFor(key)];
    for (const auto& entry : bucket)
    {
        if (entry.first == key)
            return entry.second;
    }
    return std::nullopt;
}

bool RoomDictionary::erase(unsigned key)
{
    auto& bucket = buckets_[indexFor(key)];
    for (auto it = bucket.begin(); it != bucket.end(); ++it)
    {
        if (it->first == key)
        {
            // Erase only the matching pair, preserving neighboring entries.
            bucket.erase(it);
            --entryCount_;
            return true;
        }
    }
    return false;
}

std::size_t RoomDictionary::size() const
{
    return entryCount_;
}

std::size_t RoomDictionary::bucketCount() const
{
    return buckets_.size();
}
