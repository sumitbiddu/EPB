

from behave import given, when, then
from EmbeddedPeripheralBoard import EmbeddedPeripheralBoard


# EPB Connection

@given("the EPB is connected")
def step_epb_connected(context):
    context.epb = EmbeddedPeripheralBoard()


# Stimulus Gain - Original Scenario

@when("I set the stimulus gain to 0.5")
def step_set_stimulus_gain(context):
    context.epb.set_stimulus_gain(0.5)


@then("the stimulus gain register value should be 511")
def step_check_stimulus_gain(context):
    gain = context.epb.stimulus_gain()
    assert round(gain * 1023) == 511


# Stimulus Gain - Boundary Value Analysis

@when("I set the stimulus gain to {gain:f}")
def step_set_gain_boundary(context, gain):
    context.gain = gain
    context.epb.set_stimulus_gain(gain)


@then("the stimulus gain should be {expected_gain:f}")
def step_check_gain_boundary(context, expected_gain):
    actual_gain = context.epb.stimulus_gain()
    assert abs(actual_gain - expected_gain) <= (1 / 1023)


@then("the EPB should reject the stimulus gain")
def step_check_invalid_gain(context):
    try:
        context.epb.set_stimulus_gain(context.gain)
    except ValueError:
        return

    raise AssertionError("EPB accepted an invalid stimulus gain")


# Stimulus Frequency

@when("I set the stimulus frequency to 1100 Hz with tolerance 0.01")
def step_set_stimulus_frequency(context):
    context.epb.set_stimulus_frequency(1100, tolerance=0.01)


@when("I set the stimulus frequency to 1100 Hz")
def step_set_frequency(context):
    context.epb.set_stimulus_frequency(1100)


@then("the stimulus frequency should be 1100 Hz within tolerance 0.01")
def step_check_frequency(context):
    actual_frequency = context.epb.stimulus_frequency()
    assert abs(actual_frequency - 1100) <= 1100 * 0.01


# Trigger Source

@when('I set the trigger source to "{source}"')
def step_set_trigger_source(context, source):
    context.epb.set_trigger_source(source)


@then('the trigger source should be "{source}"')
def step_check_trigger_source(context, source):
    actual_source = context.epb.get_trigger_source()
    assert actual_source == source


# Trigger Source - Negative Testing

@when('I try to set the invalid trigger source to "{source}"')
def step_try_invalid_trigger(context, source):
    context.trigger_rejected = False

    try:
        context.epb.set_trigger_source(source)
    except (ValueError, TypeError):
        context.trigger_rejected = True


@when("I try to set an empty trigger source")
def step_try_empty_trigger(context):
    context.trigger_rejected = False

    try:
        context.epb.set_trigger_source("")
    except (ValueError, TypeError):
        context.trigger_rejected = True


@then("the EPB should reject the trigger source")
def step_check_invalid_trigger(context):
    assert context.trigger_rejected is True, "EPB accepted an invalid trigger source"


# Peripheral Power

@when("I enable peripheral power")
def step_enable_power(context):
    context.epb.enable_peripheral_power()


@when("I disable peripheral power")
def step_disable_power(context):
    context.epb.disable_peripheral_power()


@then("peripheral power should be on")
def step_check_power_on(context):
    assert context.epb.is_peripheral_power_on() is True


@then("peripheral power should be off")
def step_check_power_off(context):
    assert context.epb.is_peripheral_power_on() is False


# B-Mode and M-Mode Scanning

@when("I start a B-Mode scan with coordinates 500, 500, 520, 520")
def step_start_b_mode(context):
    context.epb.scan("b", (500, 500), (520, 520))


@when("I start an M-Mode scan with coordinates 512, 512")
def step_start_m_mode(context):
    context.epb.scan("m", (512, 512))


@when("I abort the scan")
def step_abort_scan(context):
    context.epb.stop_scanning()


@then("the EPB should report that it is scanning in B-Mode")
def step_check_b_mode(context):
    assert context.epb.scan_state() == "b"


@then("the EPB should report that it is scanning in M-Mode")
def step_check_m_mode(context):
    assert context.epb.scan_state() == "m"


@then("the EPB should report that scanning has stopped")
def step_check_scan_stopped(context):
    assert context.epb.scan_state() == "stopped"


# Scan Mode - Equivalence Partitioning

@when('I start scanning in "{mode}" mode')
def step_start_scan_mode(context, mode):
    context.epb.scan(mode)


@then('the EPB should report that it is scanning in "{mode}" mode')
def step_check_scan_mode(context, mode):
    assert context.epb.scan_state() == mode


# Scan Mode - Negative Testing

@when('I try to start scanning in invalid "{mode}" mode')
def step_try_invalid_scan_mode(context, mode):
    context.scan_rejected = False

    try:
        context.epb.scan(mode)
    except (ValueError, TypeError):
        context.scan_rejected = True


@when("I try to start scanning with an empty mode")
def step_try_empty_scan_mode(context):
    context.scan_rejected = False

    try:
        context.epb.scan("")
    except (ValueError, TypeError):
        context.scan_rejected = True


@then("the EPB should reject the scan mode")
def step_check_invalid_scan_mode(context):
    assert context.scan_rejected is True, "EPB accepted an invalid scan mode"


# Audio Sample Collection

@when("I collect 20000 audio samples")
def step_collect_audio(context):
    context.audio_buffer = context.epb.collect_audio_samples(20000)


@then("the returned audio buffer should contain at least 20000 samples")
def step_check_audio_buffer(context):
    assert len(context.audio_buffer) >= 20000


# Speaker Frequency

@when("I configure the speaker frequency to 1000 Hz")
def step_configure_speaker_frequency(context):
    context.epb.set_stimulus_frequency(1000)


@then("the speaker frequency should be within the AFR range of 20 to 20000 Hz")
def step_check_speaker_frequency(context):
    frequency = context.epb.stimulus_frequency()
    assert 20 <= frequency <= 20000


# Sound Control

@when("I enable sound")
def step_enable_sound(context):
    context.epb.enable_sound()


@when("I disable sound")
def step_disable_sound(context):
    context.epb.disable_sound()


@then("sound should be on")
def step_check_sound_on(context):
    assert context.epb.is_sound_on() is True


@then("sound should be off")
def step_check_sound_off(context):
    assert context.epb.is_sound_on() is False
