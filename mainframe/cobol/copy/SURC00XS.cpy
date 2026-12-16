      * ==================================================================
      * COPYBOOK : SURC00XS - EMEA CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC00XS.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(10).
           05  SURC-SETTLEMENT-DATE       PIC 9(8).
           05  SURC-SETTLEMENT-DATE-R REDEFINES SURC-SETTLEMENT-DATE.
               10  SURC-YYYY  PIC 9(4).
               10  SURC-MM    PIC 99.
               10  SURC-DD    PIC 99.
           05  SURC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURC-STATUS-CODE           PIC X(3).
           05  SURC-INSURED-NAME          PIC X(60).
           05  SURC-PERIL-CODE            PIC X(4).
           05  SURC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURC-UPDATED-TS            PIC X(26).
           05  SURC-LIEN-FLAG             PIC X.
           05  SURC-EXPIRY-DATE           PIC 9(8).
           05  SURC-EXPIRY-DATE-R REDEFINES SURC-EXPIRY-DATE.
               10  SURC-YYYY  PIC 9(4).
               10  SURC-MM    PIC 99.
               10  SURC-DD    PIC 99.
           05  SURC-REMARKS               PIC X(120).
           05  SURC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURC-QUANTITY              PIC S9(9) COMP.
           05  SURC-FILLER          PIC X(32).
