      * ==================================================================
      * COPYBOOK : DOCS03JC - GULF STORAGE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCS03JC.
           05  DOCS-REC-TYPE        PIC X(2).
           05  DOCS-DOCUMENT-NO           PIC X(12).
           05  DOCS-STORAGE-REF           PIC X(16).
           05  DOCS-VOYAGE-REF            PIC X(16).
           05  DOCS-SETTLEMENT-DATE       PIC 9(8).
           05  DOCS-SETTLEMENT-DATE-R REDEFINES DOCS-SETTLEMENT-DATE.
               10  DOCS-YYYY  PIC 9(4).
               10  DOCS-MM    PIC 99.
               10  DOCS-DD    PIC 99.
           05  DOCS-APPROVED-FLAG         PIC X.
           05  DOCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCS-SURVEYOR-REF          PIC X(12).
           05  DOCS-REMARKS               PIC X(120).
           05  DOCS-BROKER-REF            PIC X(14).
           05  DOCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCS-COUNTRY-CODE          PIC X(2).
           05  DOCS-CURRENCY-CODE         PIC X(3).
           05  DOCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCS-FILLER          PIC X(16).
