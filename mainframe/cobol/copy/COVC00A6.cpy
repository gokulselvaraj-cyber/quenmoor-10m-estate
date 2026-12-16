      * ==================================================================
      * COPYBOOK : COVC00A6 - CARGO COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVC00A6.
           05  COVC-REC-TYPE        PIC X(2).
           05  COVC-COVERAGE-NO           PIC X(12).
           05  COVC-CARGO-REF             PIC X(16).
           05  COVC-CONTACT-EMAIL         PIC X(80).
           05  COVC-VESSEL-NAME           PIC X(40).
           05  COVC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVC-LIEN-FLAG             PIC X.
           05  COVC-INSURED-NAME          PIC X(60).
           05  COVC-REMARKS               PIC X(120).
           05  COVC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVC-APPROVED-FLAG         PIC X.
           05  COVC-CURRENCY-CODE         PIC X(3).
           05  COVC-CREATED-BY            PIC X(12).
           05  COVC-EXPIRY-DATE           PIC 9(8).
           05  COVC-EXPIRY-DATE-R REDEFINES COVC-EXPIRY-DATE.
               10  COVC-YYYY  PIC 9(4).
               10  COVC-MM    PIC 99.
               10  COVC-DD    PIC 99.
           05  COVC-FILLER          PIC X(22).
