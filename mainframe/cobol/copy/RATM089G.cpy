      * ==================================================================
      * COPYBOOK : RATM089G - GULF1MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM089G.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(10).
           05  RATM-INSURED-NAME          PIC X(60).
           05  RATM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATM-VESSEL-NAME           PIC X(40).
           05  RATM-SETTLEMENT-DATE       PIC 9(8).
           05  RATM-SETTLEMENT-DATE-R REDEFINES RATM-SETTLEMENT-DATE.
               10  RATM-YYYY  PIC 9(4).
               10  RATM-MM    PIC 99.
               10  RATM-DD    PIC 99.
           05  RATM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATM-PRIORITY              PIC S9(9) COMP.
           05  RATM-REMARKS               PIC X(120).
           05  RATM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATM-SURVEYOR-REF          PIC X(12).
           05  RATM-PORT-OF-DISCHARGE     PIC X(5).
           05  RATM-CURRENCY-CODE         PIC X(3).
           05  RATM-FILLER          PIC X(20).
