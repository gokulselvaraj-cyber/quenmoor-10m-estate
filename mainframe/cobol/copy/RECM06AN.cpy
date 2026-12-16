      * ==================================================================
      * COPYBOOK : RECM06AN - AMER1MARINE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM06AN.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECONCILIATION-NO     PIC X(12).
           05  RECM-MARINE-REF            PIC X(10).
           05  RECM-CARGO-CLASS           PIC X(4).
           05  RECM-SETTLEMENT-DATE       PIC 9(8).
           05  RECM-SETTLEMENT-DATE-R REDEFINES RECM-SETTLEMENT-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-UPDATED-TS            PIC X(26).
           05  RECM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-EXPIRY-DATE           PIC 9(8).
           05  RECM-EXPIRY-DATE-R REDEFINES RECM-EXPIRY-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-QUANTITY              PIC S9(9) COMP.
           05  RECM-BROKER-REF            PIC X(14).
           05  RECM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECM-COUNTRY-CODE          PIC X(2).
           05  RECM-FILLER          PIC X(39).
