      * ==================================================================
      * COPYBOOK : DOCS05RC - APAC1STORAGE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCS05RC.
           05  DOCS-REC-TYPE        PIC X(2).
           05  DOCS-DOCUMENT-NO           PIC X(12).
           05  DOCS-STORAGE-REF           PIC X(12).
           05  DOCS-CONTACT-EMAIL         PIC X(80).
           05  DOCS-EFFECTIVE-DATE        PIC 9(8).
           05  DOCS-EFFECTIVE-DATE-R REDEFINES DOCS-EFFECTIVE-DATE.
               10  DOCS-YYYY  PIC 9(4).
               10  DOCS-MM    PIC 99.
               10  DOCS-DD    PIC 99.
           05  DOCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCS-STATUS-CODE           PIC X(3).
           05  DOCS-UPDATED-TS            PIC X(26).
           05  DOCS-CANCELLED-FLAG        PIC X.
           05  DOCS-PORT-OF-LOADING       PIC X(5).
           05  DOCS-VOYAGE-REF            PIC X(16).
           05  DOCS-COUNTRY-CODE          PIC X(2).
           05  DOCS-EXPIRY-DATE           PIC 9(8).
           05  DOCS-EXPIRY-DATE-R REDEFINES DOCS-EXPIRY-DATE.
               10  DOCS-YYYY  PIC 9(4).
               10  DOCS-MM    PIC 99.
               10  DOCS-DD    PIC 99.
           05  DOCS-VESSEL-NAME           PIC X(40).
           05  DOCS-CREATED-BY            PIC X(12).
           05  DOCS-FILLER          PIC X(16).
