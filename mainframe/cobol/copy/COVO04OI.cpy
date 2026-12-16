      * ==================================================================
      * COPYBOOK : COVO04OI - LEVANT OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO04OI.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(16).
           05  COVO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVO-BROKER-REF            PIC X(14).
           05  COVO-SURVEYOR-REF          PIC X(12).
           05  COVO-INSURED-NAME          PIC X(60).
           05  COVO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVO-CREATED-TS            PIC X(26).
           05  COVO-CREATED-BY            PIC X(12).
           05  COVO-VESSEL-NAME           PIC X(40).
           05  COVO-VOYAGE-REF            PIC X(16).
           05  COVO-FILLER          PIC X(34).
