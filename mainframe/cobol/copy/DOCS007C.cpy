      * ==================================================================
      * COPYBOOK : DOCS007C - STORAGE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCS007C.
           05  DOCS-REC-TYPE        PIC X(2).
           05  DOCS-DOCUMENT-NO           PIC X(12).
           05  DOCS-STORAGE-REF           PIC X(16).
           05  DOCS-PORT-OF-LOADING       PIC X(5).
           05  DOCS-STATUS-CODE           PIC X(3).
           05  DOCS-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCS-QUANTITY              PIC S9(9) COMP.
           05  DOCS-REMARKS               PIC X(120).
           05  DOCS-COUNTRY-CODE          PIC X(2).
           05  DOCS-VESSEL-NAME           PIC X(40).
           05  DOCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCS-LIEN-FLAG             PIC X.
           05  DOCS-FILLER          PIC X(16).
