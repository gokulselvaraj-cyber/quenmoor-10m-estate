      * ==================================================================
      * COPYBOOK : DOCS06BC - AMER1STORAGE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCS06BC.
           05  DOCS-REC-TYPE        PIC X(2).
           05  DOCS-DOCUMENT-NO           PIC X(12).
           05  DOCS-STORAGE-REF           PIC X(10).
           05  DOCS-APPROVED-FLAG         PIC X.
           05  DOCS-UPDATED-TS            PIC X(26).
           05  DOCS-CURRENCY-CODE         PIC X(3).
           05  DOCS-CANCELLED-FLAG        PIC X.
           05  DOCS-QUANTITY              PIC S9(9) COMP.
           05  DOCS-SETTLEMENT-DATE       PIC 9(8).
           05  DOCS-SETTLEMENT-DATE-R REDEFINES DOCS-SETTLEMENT-DATE.
               10  DOCS-YYYY  PIC 9(4).
               10  DOCS-MM    PIC 99.
               10  DOCS-DD    PIC 99.
           05  DOCS-PERIL-CODE            PIC X(4).
           05  DOCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCS-REMARKS               PIC X(120).
           05  DOCS-VOYAGE-REF            PIC X(16).
           05  DOCS-FILLER          PIC X(16).
