#ifndef updatable_h
#define updatable_h

class updatable {
public:
    virtual void update(float frame_time) = 0;
    virtual ~updatable() = default;
};

#endif