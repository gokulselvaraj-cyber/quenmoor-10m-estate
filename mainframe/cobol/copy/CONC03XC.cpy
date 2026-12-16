      * ==================================================================
      * COPYBOOK : CONC03XC - BALTIC CARGO CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC03XC.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONDITION-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-UPDATED-TS            PIC X(26).
           05  CONC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONC-PERIL-CODE            PIC X(4).
           05  CONC-CARGO-CLASS           PIC X(4).
           05  CONC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONC-EXPIRY-DATE           PIC 9(8).
           05  CONC-EXPIRY-DATE-R REDEFINES CONC-EXPIRY-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-PORT-OF-DISCHARGE     PIC X(5).
           05  CONC-SETTLEMENT-DATE       PIC 9(8).
           05  CONC-SETTLEMENT-DATE-R REDEFINES CONC-SETTLEMENT-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-FILLER          PIC X(16).
