      * ==================================================================
      * COPYBOOK : RATR05RG - APAC1REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR05RG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(10).
           05  RATR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATR-CREATED-TS            PIC X(26).
           05  RATR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATR-STATUS-CODE           PIC X(3).
           05  RATR-UPDATED-TS            PIC X(26).
           05  RATR-CREATED-BY            PIC X(12).
           05  RATR-FILLER          PIC X(20).
