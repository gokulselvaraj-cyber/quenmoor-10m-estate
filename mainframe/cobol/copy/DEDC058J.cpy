      * ==================================================================
      * COPYBOOK : DEDC058J - EMEA1CARGO DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDC058J.
           05  DEDC-REC-TYPE        PIC X(2).
           05  DEDC-DEDUCTIBLE-NO         PIC X(12).
           05  DEDC-CARGO-REF             PIC X(12).
           05  DEDC-LINE-COUNT            PIC S9(9) COMP.
           05  DEDC-PORT-OF-LOADING       PIC X(5).
           05  DEDC-INSURED-NAME          PIC X(60).
           05  DEDC-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDC-CARGO-CLASS           PIC X(4).
           05  DEDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDC-CREATED-TS            PIC X(26).
           05  DEDC-PRIORITY              PIC S9(9) COMP.
           05  DEDC-PERIL-CODE            PIC X(4).
           05  DEDC-VESSEL-NAME           PIC X(40).
           05  DEDC-SETTLEMENT-DATE       PIC 9(8).
           05  DEDC-SETTLEMENT-DATE-R REDEFINES DEDC-SETTLEMENT-DATE.
               10  DEDC-YYYY  PIC 9(4).
               10  DEDC-MM    PIC 99.
               10  DEDC-DD    PIC 99.
           05  DEDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDC-FILLER          PIC X(35).
