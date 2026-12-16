      * ==================================================================
      * COPYBOOK : COVO01CI - APAC OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO01CI.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(10).
           05  COVO-REMARKS               PIC X(120).
           05  COVO-PERIL-CODE            PIC X(4).
           05  COVO-VESSEL-NAME           PIC X(40).
           05  COVO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVO-APPROVED-FLAG         PIC X.
           05  COVO-VOYAGE-REF            PIC X(16).
           05  COVO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVO-FILLER          PIC X(34).
