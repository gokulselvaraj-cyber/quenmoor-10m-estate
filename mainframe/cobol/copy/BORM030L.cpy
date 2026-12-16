      * ==================================================================
      * COPYBOOK : BORM030L - IBERIA MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM030L.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(16).
           05  BORM-PORT-OF-LOADING       PIC X(5).
           05  BORM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORM-EXPIRY-DATE           PIC 9(8).
           05  BORM-EXPIRY-DATE-R REDEFINES BORM-EXPIRY-DATE.
               10  BORM-YYYY  PIC 9(4).
               10  BORM-MM    PIC 99.
               10  BORM-DD    PIC 99.
           05  BORM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORM-TREATY-REF            PIC X(12).
           05  BORM-UPDATED-TS            PIC X(26).
           05  BORM-CURRENCY-CODE         PIC X(3).
           05  BORM-CREATED-BY            PIC X(12).
           05  BORM-PORT-OF-DISCHARGE     PIC X(5).
           05  BORM-FILLER          PIC X(37).
