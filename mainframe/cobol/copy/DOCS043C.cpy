      * ==================================================================
      * COPYBOOK : DOCS043C - BALTIC STORAGE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCS043C.
           05  DOCS-REC-TYPE        PIC X(2).
           05  DOCS-DOCUMENT-NO           PIC X(12).
           05  DOCS-STORAGE-REF           PIC X(10).
           05  DOCS-PERIL-CODE            PIC X(4).
           05  DOCS-SURVEYOR-REF          PIC X(12).
           05  DOCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCS-TREATY-REF            PIC X(12).
           05  DOCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCS-QUANTITY              PIC S9(9) COMP.
           05  DOCS-CURRENCY-CODE         PIC X(3).
           05  DOCS-EFFECTIVE-DATE        PIC 9(8).
           05  DOCS-EFFECTIVE-DATE-R REDEFINES DOCS-EFFECTIVE-DATE.
               10  DOCS-YYYY  PIC 9(4).
               10  DOCS-MM    PIC 99.
               10  DOCS-DD    PIC 99.
           05  DOCS-PRIORITY              PIC S9(9) COMP.
           05  DOCS-FILLER          PIC X(16).
