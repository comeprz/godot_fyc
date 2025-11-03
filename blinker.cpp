#include "blinker.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/global_constants.hpp>

namespace godot {

    void Blinker::_bind_methods() {
        ClassDB::bind_method(D_METHOD("set_interval", "seconds"), &Blinker::set_interval);
        ClassDB::bind_method(D_METHOD("get_interval"), &Blinker::get_interval);

        ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "interval"), "set_interval", "get_interval");

        // Signal avec un argument "count"
        ADD_SIGNAL(MethodInfo("blinked", PropertyInfo(Variant::INT, "count")));

        // Méthode appelée quand le signal est reçu
        ClassDB::bind_method(D_METHOD("_on_blinked", "count"), &Blinker::_on_blinked);
    }

    void Blinker::set_interval(double p_interval) {
        interval = p_interval;
    }

    double Blinker::get_interval() const {
        return interval;
    }

    void Blinker::_ready() {
        connect("blinked", Callable(this, "_on_blinked"));
    }

    void Blinker::_process(double delta) {
        time_acc += delta;

        if (time_acc >= interval) {
            time_acc = 0.0;
            on = !on;
            set_visible(on);

            blink_count++;
            emit_signal("blinked", blink_count);
        }
    }

    void Blinker::_on_blinked(int count) {
        UtilityFunctions::print("Blink numéro : ", count);
    }

} // namespace godot
