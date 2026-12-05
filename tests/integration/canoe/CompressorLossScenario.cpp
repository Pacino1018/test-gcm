// CANoe HIL scenario: remove BCM_AC_CompressorFeedback for more than 500 ms.
// Expected: compressor command = Off, fan = Low, DTC C100_COMPR_FEEDBACK_LOST active,
// and HMI receives FaultDegraded.
