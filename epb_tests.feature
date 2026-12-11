
Feature: Embedded Peripheral Board functionality

  # Original Scenarios

  Scenario: Configure stimulus gain
    Given the EPB is connected
    When I set the stimulus gain to 0.5
    Then the stimulus gain register value should be 511

  Scenario: Configure stimulus frequency
    Given the EPB is connected
    When I set the stimulus frequency to 1100 Hz with tolerance 0.01
    Then the stimulus frequency should be 1100 Hz within tolerance 0.01

  Scenario: Configure AUX trigger
    Given the EPB is connected
    When I set the trigger source to "aux"
    Then the trigger source should be "aux"

  Scenario: Configure laser trigger
    Given the EPB is connected
    When I set the trigger source to "ss"
    Then the trigger source should be "ss"

  Scenario: Enable peripheral power
    Given the EPB is connected
    When I enable peripheral power
    Then peripheral power should be on

  Scenario: Disable peripheral power
    Given the EPB is connected
    When I disable peripheral power
    Then peripheral power should be off

  Scenario: Perform B-Mode scan
    Given the EPB is connected
    When I start a B-Mode scan with coordinates 500, 500, 520, 520
    Then the EPB should report that it is scanning in B-Mode

  Scenario: Stop B-Mode scan
    Given the EPB is connected
    When I start a B-Mode scan with coordinates 500, 500, 520, 520
    And I abort the scan
    Then the EPB should report that scanning has stopped

  Scenario: Perform M-Mode scan
    Given the EPB is connected
    When I start an M-Mode scan with coordinates 512, 512
    Then the EPB should report that it is scanning in M-Mode

  Scenario: Stop M-Mode scan
    Given the EPB is connected
    When I start an M-Mode scan with coordinates 512, 512
    And I abort the scan
    Then the EPB should report that scanning has stopped

  Scenario: Collect audio samples
    Given the EPB is connected
    When I set the trigger source to "aux"
    And I set the stimulus gain to 0.5
    And I set the stimulus frequency to 1100 Hz
    And I start an M-Mode scan with coordinates 500, 500
    And I collect 20000 audio samples
    Then the returned audio buffer should contain at least 20000 samples

  Scenario: Configure speaker frequency within AFR
    Given the EPB is connected
    When I configure the speaker frequency to 1000 Hz
    Then the speaker frequency should be within the AFR range of 20 to 20000 Hz

  Scenario: Enable sound
    Given the EPB is connected
    When I enable sound
    Then sound should be on

  Scenario: Disable sound
    Given the EPB is connected
    When I disable sound
    Then sound should be off


  # Boundary Value Analysis - Stimulus Gain

  Scenario Outline: Configure stimulus gain at boundary values
    Given the EPB is connected
    When I set the stimulus gain to <gain>
    Then the stimulus gain should be <expected_gain>

    Examples:
      | gain  | expected_gain |
      | 0.0   | 0.0           |
      | 0.01  | 0.01          |
      | 0.99  | 0.99          |
      | 1.0   | 1.0           |

  Scenario Outline: Reject stimulus gain outside valid range
    Given the EPB is connected
    When I try to set the stimulus gain to <gain>
    Then the EPB should reject the stimulus gain

    Examples:
      | gain  |
      | -0.01 |
      | 1.01  |


  # Equivalence Partitioning - Trigger Source

  Scenario Outline: Configure valid trigger sources
    Given the EPB is connected
    When I set the trigger source to "<source>"
    Then the trigger source should be "<source>"

    Examples:
      | source |
      | aux    |
      | ss     |


  # Negative Testing - Trigger Source

  Scenario Outline: Reject invalid trigger sources
    Given the EPB is connected
    When I try to set the invalid trigger source to "<source>"
    Then the EPB should reject the trigger source

    Examples:
      | source |
      | xyz    |

  Scenario: Reject empty trigger source
    Given the EPB is connected
    When I try to set an empty trigger source
    Then the EPB should reject the trigger source


  # Equivalence Partitioning - Scan Mode

  Scenario Outline: Start scanning using valid scan modes
    Given the EPB is connected
    When I start scanning in "<mode>" mode
    Then the EPB should report that it is scanning in "<mode>" mode

    Examples:
      | mode |
      | m    |
      | b    |
      | c    |


  # Negative Testing - Scan Mode

  Scenario Outline: Reject invalid scan modes
    Given the EPB is connected
    When I try to start scanning in invalid "<mode>" mode
    Then the EPB should reject the scan mode

    Examples:
      | mode |
      | x    |

  Scenario: Reject empty scan mode
    Given the EPB is connected
    When I try to start scanning with an empty mode
    Then the EPB should reject the scan mode
