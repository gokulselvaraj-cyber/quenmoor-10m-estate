      * ==================================================================
      * COPYBOOK : DOCS07ZC - GULF1STORAGE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCS07ZC.
           05  DOCS-REC-TYPE        PIC X(2).
           05  DOCS-DOCUMENT-NO           PIC X(12).
           05  DOCS-STORAGE-REF           PIC X(12).
           05  DOCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCS-COUNTRY-CODE          PIC X(2).
           05  DOCS-CREATED-TS            PIC X(26).
           05  DOCS-QUANTITY              PIC S9(9) COMP.
           05  DOCS-SETTLEMENT-DATE       PIC 9(8).
           05  DOCS-SETTLEMENT-DATE-R REDEFINES DOCS-SETTLEMENT-DATE.
               10  DOCS-YYYY  PIC 9(4).
               10  DOCS-MM    PIC 99.
               10  DOCS-DD    PIC 99.
           05  DOCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCS-CARGO-CLASS           PIC X(4).
           05  DOCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCS-PORT-OF-LOADING       PIC X(5).
           05  DOCS-FILLER          PIC X(16).
