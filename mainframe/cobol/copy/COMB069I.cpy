      * ==================================================================
      * COPYBOOK : COMB069I - AMER1BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB069I.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(12).
           05  COMB-LINE-COUNT            PIC S9(9) COMP.
           05  COMB-REMARKS               PIC X(120).
           05  COMB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMB-CREATED-TS            PIC X(26).
           05  COMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMB-VESSEL-NAME           PIC X(40).
           05  COMB-TREATY-REF            PIC X(12).
           05  COMB-UPDATED-TS            PIC X(26).
           05  COMB-PORT-OF-DISCHARGE     PIC X(5).
           05  COMB-CURRENCY-CODE         PIC X(3).
           05  COMB-SETTLEMENT-DATE       PIC 9(8).
           05  COMB-SETTLEMENT-DATE-R REDEFINES COMB-SETTLEMENT-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-FILLER          PIC X(22).
