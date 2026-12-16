      * ==================================================================
      * COPYBOOK : CARM032W - IBERIA MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM032W.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(16).
           05  CARM-QUANTITY              PIC S9(9) COMP.
           05  CARM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARM-CANCELLED-FLAG        PIC X.
           05  CARM-CURRENCY-CODE         PIC X(3).
           05  CARM-CREATED-TS            PIC X(26).
           05  CARM-REMARKS               PIC X(120).
           05  CARM-VOYAGE-REF            PIC X(16).
           05  CARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARM-PORT-OF-DISCHARGE     PIC X(5).
           05  CARM-INSURED-NAME          PIC X(60).
           05  CARM-FILLER          PIC X(24).
