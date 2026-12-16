      * ==================================================================
      * COPYBOOK : PREO03MH - GULF OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO03MH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(12).
           05  PREO-CREATED-BY            PIC X(12).
           05  PREO-REMARKS               PIC X(120).
           05  PREO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREO-INSURED-NAME          PIC X(60).
           05  PREO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREO-CURRENCY-CODE         PIC X(3).
           05  PREO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREO-BROKER-REF            PIC X(14).
           05  PREO-FILLER          PIC X(33).
