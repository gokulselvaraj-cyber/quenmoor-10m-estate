      * ==================================================================
      * COPYBOOK : LEDL02H1 - NORDIC LIABILITY LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDL02H1.
           05  LEDL-REC-TYPE        PIC X(2).
           05  LEDL-LEDGER-NO             PIC X(12).
           05  LEDL-LIABILITY-REF         PIC X(12).
           05  LEDL-TREATY-REF            PIC X(12).
           05  LEDL-REMARKS               PIC X(120).
           05  LEDL-APPROVED-FLAG         PIC X.
           05  LEDL-QUANTITY              PIC S9(9) COMP.
           05  LEDL-COUNTRY-CODE          PIC X(2).
           05  LEDL-PERIL-CODE            PIC X(4).
           05  LEDL-INSURED-NAME          PIC X(60).
           05  LEDL-FILLER          PIC X(29).
