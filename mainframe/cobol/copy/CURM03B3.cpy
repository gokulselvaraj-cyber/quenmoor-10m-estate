      * ==================================================================
      * COPYBOOK : CURM03B3 - IBERIA MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM03B3.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(10).
           05  CURM-CREATED-TS            PIC X(26).
           05  CURM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURM-PORT-OF-DISCHARGE     PIC X(5).
           05  CURM-SURVEYOR-REF          PIC X(12).
           05  CURM-REMARKS               PIC X(120).
           05  CURM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURM-PORT-OF-LOADING       PIC X(5).
           05  CURM-UPDATED-TS            PIC X(26).
           05  CURM-LINE-COUNT            PIC S9(9) COMP.
           05  CURM-FILLER          PIC X(31).
