      * ==================================================================
      * COPYBOOK : DOCS07FC - IBERIA1STORAGE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCS07FC.
           05  DOCS-REC-TYPE        PIC X(2).
           05  DOCS-DOCUMENT-NO           PIC X(12).
           05  DOCS-STORAGE-REF           PIC X(16).
           05  DOCS-REMARKS               PIC X(120).
           05  DOCS-PERIL-CODE            PIC X(4).
           05  DOCS-CONTACT-EMAIL         PIC X(80).
           05  DOCS-EFFECTIVE-DATE        PIC 9(8).
           05  DOCS-EFFECTIVE-DATE-R REDEFINES DOCS-EFFECTIVE-DATE.
               10  DOCS-YYYY  PIC 9(4).
               10  DOCS-MM    PIC 99.
               10  DOCS-DD    PIC 99.
           05  DOCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCS-LIEN-FLAG             PIC X.
           05  DOCS-FILLER          PIC X(16).
