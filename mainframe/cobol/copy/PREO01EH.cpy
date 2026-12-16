      * ==================================================================
      * COPYBOOK : PREO01EH - APAC OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO01EH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(12).
           05  PREO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREO-COUNTRY-CODE          PIC X(2).
           05  PREO-INSURED-NAME          PIC X(60).
           05  PREO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREO-CREATED-TS            PIC X(26).
           05  PREO-APPROVED-FLAG         PIC X.
           05  PREO-FILLER          PIC X(33).
