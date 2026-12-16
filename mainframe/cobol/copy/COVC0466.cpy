      * ==================================================================
      * COPYBOOK : COVC0466 - BALTIC CARGO COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVC0466.
           05  COVC-REC-TYPE        PIC X(2).
           05  COVC-COVERAGE-NO           PIC X(12).
           05  COVC-CARGO-REF             PIC X(10).
           05  COVC-CREATED-TS            PIC X(26).
           05  COVC-COUNTRY-CODE          PIC X(2).
           05  COVC-CONTACT-EMAIL         PIC X(80).
           05  COVC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVC-VESSEL-NAME           PIC X(40).
           05  COVC-REMARKS               PIC X(120).
           05  COVC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVC-APPROVED-FLAG         PIC X.
           05  COVC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVC-CARGO-CLASS           PIC X(4).
           05  COVC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVC-FILLER          PIC X(22).
