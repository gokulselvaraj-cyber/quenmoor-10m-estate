      * ==================================================================
      * COPYBOOK : COVO008I - OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO008I.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(12).
           05  COVO-UPDATED-TS            PIC X(26).
           05  COVO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVO-LIEN-FLAG             PIC X.
           05  COVO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVO-STATUS-CODE           PIC X(3).
           05  COVO-COUNTRY-CODE          PIC X(2).
           05  COVO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVO-FILLER          PIC X(34).
