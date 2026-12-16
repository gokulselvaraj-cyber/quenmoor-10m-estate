      * ==================================================================
      * COPYBOOK : DOCS02FC - NORDIC STORAGE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCS02FC.
           05  DOCS-REC-TYPE        PIC X(2).
           05  DOCS-DOCUMENT-NO           PIC X(12).
           05  DOCS-STORAGE-REF           PIC X(10).
           05  DOCS-SURVEYOR-REF          PIC X(12).
           05  DOCS-CREATED-TS            PIC X(26).
           05  DOCS-LIEN-FLAG             PIC X.
           05  DOCS-COUNTRY-CODE          PIC X(2).
           05  DOCS-STATUS-CODE           PIC X(3).
           05  DOCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCS-PRIORITY              PIC S9(9) COMP.
           05  DOCS-CURRENCY-CODE         PIC X(3).
           05  DOCS-FILLER          PIC X(16).
