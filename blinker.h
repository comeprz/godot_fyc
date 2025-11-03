#pragma once

#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {

    class Blinker : public Sprite2D {
        GDCLASS(Blinker, Sprite2D);

        double time_acc = 0.0;
        double interval = 0.5;
        bool on = false;
        int blink_count = 0;

    protected:
        static void _bind_methods();

    public:
        Blinker() = default;
        ~Blinker() = default;

        void _ready() override;
        
        void _process(double delta) override;
        void _on_blinked(int count);

        void set_interval(double p_interval);
        double get_interval() const;
    };

} // namespace godot