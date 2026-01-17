#pragma once

namespace NnConst {
    // Сенсоры (минимальный набор, потом расширишь):
    // [1, velX, velZ, angVelY, heightY, sin(t), cos(t), reserved]
    static constexpr int SENSOR_INPUT_COUNT = 8;

    static constexpr int HIDDEN_NEURON_COUNT = 12;
    static constexpr int ACTUATOR_OUTPUT_COUNT = 8;

    static constexpr float HIDDEN_SIGMOID_SLOPE = 1.0f;
    static constexpr float OUTPUT_SIGMOID_SLOPE = 1.0f;

    static constexpr float CONNECTION_DISABLE_THRESHOLD = 0.02f;

    // ДНК диапазоны (чтобы не улетало)
    static constexpr float DNA_INIT_MIN = -0.5f;
    static constexpr float DNA_INIT_MAX =  0.5f;

    static constexpr float DNA_MUTATION_NOISE_MIN = -0.10f;
    static constexpr float DNA_MUTATION_NOISE_MAX =  0.10f;

    static constexpr float DNA_CLAMP_MIN = -3.0f;
    static constexpr float DNA_CLAMP_MAX =  3.0f;

    // Настройки “мышц”
    static constexpr float OUTPUT_FORCE_MIN   = 0.2f;
    static constexpr float OUTPUT_FORCE_MAX   = 2.0f;

    static constexpr float OUTPUT_INERTIA_MIN = 0.0f;
    static constexpr float OUTPUT_INERTIA_MAX = 0.95f;

    // ===== DNA layout sizes =====
    static constexpr int DNA_W_INPUT_HIDDEN = SENSOR_INPUT_COUNT * HIDDEN_NEURON_COUNT;
    static constexpr int DNA_B_HIDDEN       = HIDDEN_NEURON_COUNT;

    static constexpr int DNA_W_HIDDEN_OUT   = HIDDEN_NEURON_COUNT * ACTUATOR_OUTPUT_COUNT;
    static constexpr int DNA_B_OUT          = ACTUATOR_OUTPUT_COUNT;

    static constexpr int DNA_OUT_FORCE      = ACTUATOR_OUTPUT_COUNT;
    static constexpr int DNA_OUT_INERTIA    = ACTUATOR_OUTPUT_COUNT;

    static constexpr int DNA_SIZE =
        DNA_W_INPUT_HIDDEN + DNA_B_HIDDEN +
        DNA_W_HIDDEN_OUT   + DNA_B_OUT +
        DNA_OUT_FORCE      + DNA_OUT_INERTIA;
}
