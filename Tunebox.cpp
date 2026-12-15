#include <iostream>
#include <map>
#include <optional>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

struct Song {
    std::string title;
    std::string artist;
    std::string genre;
    int durationSeconds = 0;

    std::string formattedDuration() const {
        int mins = durationSeconds / 60;
        int secs = durationSeconds % 60;
        std::string secStr = (secs < 10 ? "0" : "") + std::to_string(secs);
        return std::to_string(mins) + ":" + secStr;
    }
};

// 1. Hash Table: O(1) average lookup/duplicate check by title
class CatalogDirectory {
public:
    bool insert(const Song& song) {
        return byTitle_.emplace(song.title, song).second;
    }

    std::optional<Song> findByTitle(const std::string& title) const {
        auto it = byTitle_.find(title);
        if (it == byTitle_.end()) return std::nullopt;
        return it->second;
    }

    std::vector<Song> allSongs() const {
        std::vector<Song> result;
        result.reserve(byTitle_.size());
        for (const auto& [title, song] : byTitle_) {
            result.push_back(song);
        }
        return result;
    }

private:
    std::unordered_map<std::string, Song> byTitle_;
};

// 2. Singly Linked List: Ordered playlist with O(1) tail append
class Playlist {
public:
    explicit Playlist(std::string name) : name_(std::move(name)) {}

    ~Playlist() {
        Node* curr = head_;
        while (curr != nullptr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    Playlist(const Playlist&) = delete;
    Playlist& operator=(const Playlist&) = delete;

    void append(const Song& song) {
        Node* node = new Node(song);
        if (tail_ == nullptr) {
            head_ = tail_ = node;
        }
        else {
            tail_->next = node;
            tail_ = node;
        }
        ++count_;
    }

    bool removeByTitle(const std::string& title) {
        Node* prev = nullptr;
        Node* curr = head_;
        while (curr != nullptr) {
            if (curr->song.title == title) {
                if (prev == nullptr) head_ = curr->next;
                else prev->next = curr->next;
                if (curr == tail_) tail_ = prev;
                delete curr;
                --count_;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    std::vector<Song> tracks() const {
        std::vector<Song> list;
        list.reserve(count_);
        for (Node* curr = head_; curr != nullptr; curr = curr->next) {
            list.push_back(curr->song);
        }
        return list;
    }

private:
    struct Node {
        Song song;
        Node* next;
        explicit Node(const Song& s, Node* nxt = nullptr) : song(s), next(nxt) {}
    };

    std::string name_;
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t count_ = 0;
};

// 3. FIFO Queue: Upcoming playback queue with O(1) enqueue/dequeue
class PlaybackQueue {
public:
    void enqueue(const Song& song) { queue_.push(song); }

    std::optional<Song> playNext() {
        if (queue_.empty()) return std::nullopt;
        Song next = queue_.front();
        queue_.pop();
        return next;
    }

    std::size_t size() const { return queue_.size(); }

private:
    std::queue<Song> queue_;
};

// 4. Tree (Sorted Genre -> Artist -> Song hierarchy): O(N) print traversal
class CatalogTree {
public:
    void insert(const Song& song) {
        hierarchy_[song.genre][song.artist].push_back(song);
    }

    void printHierarchy() const {
        if (hierarchy_.empty()) {
            std::cout << "  [Catalog Tree Empty]\n";
            return;
        }
        for (const auto& [genre, artists] : hierarchy_) {
            std::cout << "  Genre: " << genre << "\n";
            for (const auto& [artist, songs] : artists) {
                std::cout << "    Artist: " << artist << "\n";
                for (const auto& song : songs) {
                    std::cout << "      - " << song.title
                        << " (" << song.formattedDuration() << ")\n";
                }
            }
        }
    }

private:
    std::map<std::string, std::map<std::string, std::vector<Song>>> hierarchy_;
};

// 5. Graph (Adjacency List + BFS): Recommends tracks sharing artist or genre
class SimilarityGraph {
public:
    void buildSimilarityEdges(const std::vector<Song>& songs) {
        adj_.clear();
        for (const auto& s : songs) {
            adj_[s.title];
        }
        for (std::size_t i = 0; i < songs.size(); ++i) {
            for (std::size_t j = i + 1; j < songs.size(); ++j) {
                if (songs[i].artist == songs[j].artist || songs[i].genre == songs[j].genre) {
                    adj_[songs[i].title].push_back(songs[j].title);
                    adj_[songs[j].title].push_back(songs[i].title);
                }
            }
        }
    }

    std::vector<std::string> recommendSimilar(const std::string& startTitle, std::size_t maxRecs = 3) const {
        std::vector<std::string> recs;
        auto startIt = adj_.find(startTitle);
        if (startIt == adj_.end() || maxRecs == 0) return recs;

        std::unordered_set<std::string> visited;
        std::queue<std::string> q;
        visited.insert(startTitle);
        q.push(startTitle);

        while (!q.empty() && recs.size() < maxRecs) {
            std::string curr = q.front();
            q.pop();
            for (const auto& neighbor : adj_.at(curr)) {
                if (visited.insert(neighbor).second) {
                    recs.push_back(neighbor);
                    if (recs.size() >= maxRecs) break;
                    q.push(neighbor);
                }
            }
        }
        return recs;
    }

private:
    std::unordered_map<std::string, std::vector<std::string>> adj_;
};

class TuneBoxEngine {
public:
    explicit TuneBoxEngine(std::string playlistName = "Favorites")
        : playlist_(std::move(playlistName)) {
    }

    void loadStarterCatalog(const std::vector<Song>& songs) {
        for (const auto& s : songs) {
            if (catalog_.insert(s)) {
                tree_.insert(s);
            }
        }
        graph_.buildSimilarityEdges(catalog_.allSongs());
    }

    std::optional<Song> searchSong(const std::string& title) const {
        return catalog_.findByTitle(title);
    }

    bool addToPlaylist(const std::string& title) {
        auto found = catalog_.findByTitle(title);
        if (!found) return false;
        playlist_.append(*found);
        return true;
    }

    bool queueSong(const std::string& title) {
        auto found = catalog_.findByTitle(title);
        if (!found) return false;
        queue_.enqueue(*found);
        return true;
    }

    std::optional<Song> playNextTrack() { return queue_.playNext(); }
    void printCatalogTree() const { tree_.printHierarchy(); }
    std::vector<std::string> getRecommendations(const std::string& title, std::size_t limit = 3) const {
        return graph_.recommendSimilar(title, limit);
    }
    std::vector<Song> playlistTracks() const { return playlist_.tracks(); }
    std::size_t queueSize() const { return queue_.size(); }

private:
    CatalogDirectory catalog_;
    Playlist playlist_;
    PlaybackQueue queue_;
    CatalogTree tree_;
    SimilarityGraph graph_;
};

int main() {
    TuneBoxEngine engine("Study Session");

    std::vector<Song> starterSongs = {
        {"Blinding Lights", "The Weeknd", "Synthpop", 200},
        {"Save Your Tears", "The Weeknd", "Synthpop", 215},
        {"Midnight City", "M83", "Synthpop", 243},
        {"Sunflower", "Post Malone", "Hip-Hop", 158},
        {"Circles", "Post Malone", "Pop", 215}
    };

    engine.loadStarterCatalog(starterSongs);

    std::cout << "=== TuneBox Scaffold End-to-End Check ===\n\n";

    if (auto found = engine.searchSong("Blinding Lights")) {
        std::cout << "[Search] Found: " << found->title
            << " by " << found->artist
            << " [" << found->genre << ", " << found->formattedDuration() << "]\n";
    }

    engine.addToPlaylist("Blinding Lights");
    engine.addToPlaylist("Sunflower");
    engine.queueSong("Blinding Lights");
    engine.queueSong("Circles");

    std::cout << "[Playlist] 'Study Session' count: " << engine.playlistTracks().size() << "\n";
    std::cout << "[Queue] Upcoming tracks before playback: " << engine.queueSize() << "\n";

    if (auto playing = engine.playNextTrack()) {
        std::cout << "[Now Playing] " << playing->title << " - " << playing->artist << "\n";
    }
    std::cout << "[Queue] Remaining tracks after dequeue: " << engine.queueSize() << "\n\n";

    std::cout << "[Catalog Tree]\n";
    engine.printCatalogTree();
    std::cout << "\n";

    auto recs = engine.getRecommendations("Blinding Lights", 3);
    std::cout << "[Recommendations for 'Blinding Lights']\n";
    for (std::size_t i = 0; i < recs.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << recs[i] << "\n";
    }

    return 0;
}