      * ==================================================================
      * COPYBOOK : CARM06EW - AMER1MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM06EW.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(10).
           05  CARM-PORT-OF-DISCHARGE     PIC X(5).
           05  CARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARM-APPROVED-FLAG         PIC X.
           05  CARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARM-BROKER-REF            PIC X(14).
           05  CARM-UPDATED-TS            PIC X(26).
           05  CARM-CURRENCY-CODE         PIC X(3).
           05  CARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARM-FILLER          PIC X(24).
