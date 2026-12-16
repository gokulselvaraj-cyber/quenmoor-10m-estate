      * ==================================================================
      * COPYBOOK : DOCH016C - APAC HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH016C.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(16).
           05  DOCH-TREATY-REF            PIC X(12).
           05  DOCH-PERIL-CODE            PIC X(4).
           05  DOCH-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCH-COUNTRY-CODE          PIC X(2).
           05  DOCH-APPROVED-FLAG         PIC X.
           05  DOCH-CURRENCY-CODE         PIC X(3).
           05  DOCH-LINE-COUNT            PIC S9(9) COMP.
           05  DOCH-FILLER          PIC X(28).
