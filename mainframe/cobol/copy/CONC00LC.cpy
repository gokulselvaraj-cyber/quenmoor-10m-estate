      * ==================================================================
      * COPYBOOK : CONC00LC - EMEA CARGO CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC00LC.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONDITION-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-LINE-COUNT            PIC S9(9) COMP.
           05  CONC-SETTLEMENT-DATE       PIC 9(8).
           05  CONC-SETTLEMENT-DATE-R REDEFINES CONC-SETTLEMENT-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-REMARKS               PIC X(120).
           05  CONC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONC-CURRENCY-CODE         PIC X(3).
           05  CONC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONC-APPROVED-FLAG         PIC X.
           05  CONC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONC-QUANTITY              PIC S9(9) COMP.
           05  CONC-UPDATED-TS            PIC X(26).
           05  CONC-FILLER          PIC X(16).
