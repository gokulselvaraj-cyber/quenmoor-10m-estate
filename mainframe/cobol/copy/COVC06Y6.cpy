      * ==================================================================
      * COPYBOOK : COVC06Y6 - NORDIC1CARGO COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVC06Y6.
           05  COVC-REC-TYPE        PIC X(2).
           05  COVC-COVERAGE-NO           PIC X(12).
           05  COVC-CARGO-REF             PIC X(10).
           05  COVC-SETTLEMENT-DATE       PIC 9(8).
           05  COVC-SETTLEMENT-DATE-R REDEFINES COVC-SETTLEMENT-DATE.
               10  COVC-YYYY  PIC 9(4).
               10  COVC-MM    PIC 99.
               10  COVC-DD    PIC 99.
           05  COVC-COUNTRY-CODE          PIC X(2).
           05  COVC-SURVEYOR-REF          PIC X(12).
           05  COVC-LINE-COUNT            PIC S9(9) COMP.
           05  COVC-PORT-OF-DISCHARGE     PIC X(5).
           05  COVC-APPROVED-FLAG         PIC X.
           05  COVC-PRIORITY              PIC S9(9) COMP.
           05  COVC-VESSEL-NAME           PIC X(40).
           05  COVC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVC-EXPIRY-DATE           PIC 9(8).
           05  COVC-EXPIRY-DATE-R REDEFINES COVC-EXPIRY-DATE.
               10  COVC-YYYY  PIC 9(4).
               10  COVC-MM    PIC 99.
               10  COVC-DD    PIC 99.
           05  COVC-VOYAGE-REF            PIC X(16).
           05  COVC-FILLER          PIC X(22).
