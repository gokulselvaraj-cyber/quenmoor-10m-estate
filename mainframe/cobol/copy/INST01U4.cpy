      * ==================================================================
      * COPYBOOK : INST01U4 - AMER TRANSIT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST01U4.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSTALMENT-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(16).
           05  INST-REMARKS               PIC X(120).
           05  INST-CREATED-TS            PIC X(26).
           05  INST-LINE-COUNT            PIC S9(9) COMP.
           05  INST-PORT-OF-DISCHARGE     PIC X(5).
           05  INST-CURRENCY-CODE         PIC X(3).
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-SETTLEMENT-DATE       PIC 9(8).
           05  INST-SETTLEMENT-DATE-R REDEFINES INST-SETTLEMENT-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INST-FILLER          PIC X(20).
