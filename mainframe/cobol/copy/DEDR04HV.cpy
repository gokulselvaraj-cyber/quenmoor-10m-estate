      * ==================================================================
      * COPYBOOK : DEDR04HV - LEVANT REINSURANCE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDR04HV.
           05  DEDR-REC-TYPE        PIC X(2).
           05  DEDR-DEDUCTIBLE-NO         PIC X(12).
           05  DEDR-REINSURANCE-REF       PIC X(16).
           05  DEDR-STATUS-CODE           PIC X(3).
           05  DEDR-PORT-OF-LOADING       PIC X(5).
           05  DEDR-CREATED-TS            PIC X(26).
           05  DEDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDR-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDR-CANCELLED-FLAG        PIC X.
           05  DEDR-VESSEL-NAME           PIC X(40).
           05  DEDR-SURVEYOR-REF          PIC X(12).
           05  DEDR-APPROVED-FLAG         PIC X.
           05  DEDR-FILLER          PIC X(35).
