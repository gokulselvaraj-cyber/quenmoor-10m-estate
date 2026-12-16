      * ==================================================================
      * COPYBOOK : DEDO03IV - GULF OFFSHORE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDO03IV.
           05  DEDO-REC-TYPE        PIC X(2).
           05  DEDO-DEDUCTIBLE-NO         PIC X(12).
           05  DEDO-OFFSHORE-REF          PIC X(10).
           05  DEDO-APPROVED-FLAG         PIC X.
           05  DEDO-PERIL-CODE            PIC X(4).
           05  DEDO-CANCELLED-FLAG        PIC X.
           05  DEDO-UPDATED-TS            PIC X(26).
           05  DEDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDO-CURRENCY-CODE         PIC X(3).
           05  DEDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDO-CREATED-TS            PIC X(26).
           05  DEDO-FILLER          PIC X(23).
