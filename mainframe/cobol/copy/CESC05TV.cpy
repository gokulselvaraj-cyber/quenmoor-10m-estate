      * ==================================================================
      * COPYBOOK : CESC05TV - APAC1CARGO CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESC05TV.
           05  CESC-REC-TYPE        PIC X(2).
           05  CESC-CESSION-NO            PIC X(12).
           05  CESC-CARGO-REF             PIC X(12).
           05  CESC-SETTLEMENT-DATE       PIC 9(8).
           05  CESC-SETTLEMENT-DATE-R REDEFINES CESC-SETTLEMENT-DATE.
               10  CESC-YYYY  PIC 9(4).
               10  CESC-MM    PIC 99.
               10  CESC-DD    PIC 99.
           05  CESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESC-APPROVED-FLAG         PIC X.
           05  CESC-CREATED-BY            PIC X(12).
           05  CESC-SURVEYOR-REF          PIC X(12).
           05  CESC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESC-CARGO-CLASS           PIC X(4).
           05  CESC-VOYAGE-REF            PIC X(16).
           05  CESC-FILLER          PIC X(35).
