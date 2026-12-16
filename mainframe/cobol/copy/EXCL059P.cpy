      * ==================================================================
      * COPYBOOK : EXCL059P - EMEA1LIABILITY EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL059P.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCLUSION-NO          PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(16).
           05  EXCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCL-EFFECTIVE-DATE        PIC 9(8).
           05  EXCL-EFFECTIVE-DATE-R REDEFINES EXCL-EFFECTIVE-DATE.
               10  EXCL-YYYY  PIC 9(4).
               10  EXCL-MM    PIC 99.
               10  EXCL-DD    PIC 99.
           05  EXCL-UPDATED-TS            PIC X(26).
           05  EXCL-QUANTITY              PIC S9(9) COMP.
           05  EXCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCL-CARGO-CLASS           PIC X(4).
           05  EXCL-BROKER-REF            PIC X(14).
           05  EXCL-SETTLEMENT-DATE       PIC 9(8).
           05  EXCL-SETTLEMENT-DATE-R REDEFINES EXCL-SETTLEMENT-DATE.
               10  EXCL-YYYY  PIC 9(4).
               10  EXCL-MM    PIC 99.
               10  EXCL-DD    PIC 99.
           05  EXCL-PORT-OF-LOADING       PIC X(5).
           05  EXCL-LINE-COUNT            PIC S9(9) COMP.
           05  EXCL-FILLER          PIC X(29).
