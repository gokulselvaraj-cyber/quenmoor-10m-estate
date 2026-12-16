      * ==================================================================
      * COPYBOOK : CARC007K - CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC007K.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(16).
           05  CARC-CARGO-CLASS           PIC X(4).
           05  CARC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARC-CURRENCY-CODE         PIC X(3).
           05  CARC-PORT-OF-LOADING       PIC X(5).
           05  CARC-APPROVED-FLAG         PIC X.
           05  CARC-INSURED-NAME          PIC X(60).
           05  CARC-PRIORITY              PIC S9(9) COMP.
           05  CARC-REMARKS               PIC X(120).
           05  CARC-SETTLEMENT-DATE       PIC 9(8).
           05  CARC-SETTLEMENT-DATE-R REDEFINES CARC-SETTLEMENT-DATE.
               10  CARC-YYYY  PIC 9(4).
               10  CARC-MM    PIC 99.
               10  CARC-DD    PIC 99.
           05  CARC-FILLER          PIC X(24).
