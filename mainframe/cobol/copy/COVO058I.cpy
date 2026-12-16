      * ==================================================================
      * COPYBOOK : COVO058I - EMEA1OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO058I.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(16).
           05  COVO-LINE-COUNT            PIC S9(9) COMP.
           05  COVO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVO-INSURED-NAME          PIC X(60).
           05  COVO-TREATY-REF            PIC X(12).
           05  COVO-PERIL-CODE            PIC X(4).
           05  COVO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVO-CREATED-BY            PIC X(12).
           05  COVO-FILLER          PIC X(34).
