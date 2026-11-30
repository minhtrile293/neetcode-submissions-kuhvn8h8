class Twitter {
private:
    unordered_map<int, set<int>> userFollow;
    unordered_map<int, vector<pair<int, int>>> userTweet; // {time, tweetId}, theo thứ tự đăng
    int time;

public:
    Twitter() : time(0) {}

    void postTweet(int userId, int tweetId) {
        userTweet[userId].push_back({++time, tweetId});
    }

    vector<int> getNewsFeed(int userId) {
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> feeds; // min-heap theo time

        auto collect = [&](int user) {
            auto &v = userTweet[user];
            for (int i = (int)v.size() - 1; i >= 0; --i) {
                if (feeds.size() < 10) {
                    feeds.push(v[i]);
                } else if (v[i].first > feeds.top().first) {
                    feeds.pop();
                    feeds.push(v[i]);
                } else {
                    break; // các tweet còn lại của user này đều cũ hơn
                }
            }
        };

        collect(userId);
        for (int f : userFollow[userId])
            if (f != userId) collect(f);

        vector<int> res;
        while (!feeds.empty()) {
            res.push_back(feeds.top().second);
            feeds.pop();
        }
        reverse(res.begin(), res.end());
        return res;
    }

    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) userFollow[followerId].insert(followeeId);
    }

    void unfollow(int followerId, int followeeId) {
        userFollow[followerId].erase(followeeId);
    }
};