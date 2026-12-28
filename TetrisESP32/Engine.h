#ifndef ENGINE_H
#define ENGINE_H

#include <memory>
#include "Board.h"
#include "Block.h"
#include "square.h"
#include <random>
#include "T.h"
#include "I.h"
#include "LR.h"
#include "LL.h"
#include "SR.h"
#include "SL.h"

class Engine {
    private:
        Board board_;
        std::unique_ptr<Block> curr_block_;
        int points_;
        bool game_over_;
        bool random_mode_;
        std::mt19937 rng_;
        int high_score_;
        int last_type_ = -1;

    public:
        Engine(bool randomMode = true) : board_(10, 20), points_(0), game_over_(false), random_mode_(randomMode) , high_score_(0), rng_(std::random_device{}()){
            SpawnBlock();
        }

        void SpawnBlock(int forcedType = -1) {
            int type = 0;
            if (forcedType >= 0 && forcedType <= 6) {
                type = forcedType;
            } 
            else if (random_mode_) {
                std::uniform_int_distribution<int> dist(0, 6);
                type = dist(rng_);
                
                do {
                    type = dist(rng_);
                } while (type == last_type_);
            }

            last_type_ = type;

            switch (type) {
                case 0: curr_block_ = std::make_unique<square>(4, 0); break;
                case 1: curr_block_ = std::make_unique<T>(4, 1);      break;
                case 2: curr_block_ = std::make_unique<I>(4, 0);      break;
                case 3: curr_block_ = std::make_unique<LR>(4, 1);     break;
                case 4: curr_block_ = std::make_unique<LL>(4, 1);     break;
                case 5: curr_block_ = std::make_unique<SR>(4, 0);     break;
                case 6: curr_block_ = std::make_unique<SL>(4, 0);     break;
            }

            if (checkCollision(0, 0)) {
                game_over_ = true;
            } 
        }

        Block* getBlock() const {
        return curr_block_.get();
    }

    bool checkCollision(int dx, int dy) const {
        if (!curr_block_) return true;

        auto blocks = curr_block_->getBlocks();
        
        for (const auto& point : blocks) {
            int newX = point.x + dx;
            int newY = point.y + dy;

            if (board_.isOccupied(newX, newY)) {
                return true; 
            }
        }
        return false;
    }

    void lockBlock(){
        if (game_over_ || !curr_block_) return;
        
        auto blocks = curr_block_ -> getBlocks();

        for (const auto& point : blocks) {
            board_.setCell(point.x, point.y, curr_block_->getColor());
        }

        int n = board_.clearFullLines();

        points_ += 50 * n * (n + 1);

        if (points_ > high_score_) {
            high_score_ = points_;
        }
        SpawnBlock();
    }

    bool moveBlock(int dx, int dy) {
        if(game_over_) return false;
        if (!checkCollision(dx, dy)) {
            curr_block_->move(dx, dy);
            return true;
        }
        else{
            if(dx == 0 && dy == 1){
                lockBlock();
            }
        }
        return false; 
    }

    bool rotateBlock(){
        if (game_over_ || !curr_block_) return false;

        curr_block_->rotate();

        const int kicks[][2] {
             {0, 0}, {-1, 0}, {1, 0}, {-2, 0}, {2, 0}, {0, -1}
        };

        for (const auto& k : kicks) {
            if (!checkCollision(k[0], k[1])) {
                if (k[0] != 0 || k[1] != 0) {
                    curr_block_->move(k[0], k[1]);
                }
                return true;
            }
        }
        
        curr_block_-> undoRotate();
        return false;
    }

    void reset() {
        board_.clear();
        points_ = 0;
        game_over_ = false;
        SpawnBlock();
    }

    int getPoints() const { return points_; }
    const Board& getBoard() const { return board_; }

    int getHighScore() const { return high_score_; }
    void setHighScore(int score) {
        if (score > high_score_) {
            high_score_ = score;
        }
    }

    bool isGameOver() const { return game_over_; }
};

#endif