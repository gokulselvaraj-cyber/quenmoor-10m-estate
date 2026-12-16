      * ==================================================================
      * COPYBOOK : RECM04MN - LEVANT MARINE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM04MN.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECONCILIATION-NO     PIC X(12).
           05  RECM-MARINE-REF            PIC X(16).
           05  RECM-CANCELLED-FLAG        PIC X.
           05  RECM-CREATED-TS            PIC X(26).
           05  RECM-PORT-OF-DISCHARGE     PIC X(5).
           05  RECM-APPROVED-FLAG         PIC X.
           05  RECM-PORT-OF-LOADING       PIC X(5).
           05  RECM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECM-CARGO-CLASS           PIC X(4).
           05  RECM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECM-CREATED-BY            PIC X(12).
           05  RECM-REMARKS               PIC X(120).
           05  RECM-SURVEYOR-REF          PIC X(12).
           05  RECM-VESSEL-NAME           PIC X(40).
           05  RECM-FILLER          PIC X(39).
