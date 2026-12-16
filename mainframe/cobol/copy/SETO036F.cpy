      * ==================================================================
      * COPYBOOK : SETO036F - IBERIA OFFSHORE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETO036F.
           05  SETO-REC-TYPE        PIC X(2).
           05  SETO-SETTLEMENT-NO         PIC X(12).
           05  SETO-OFFSHORE-REF          PIC X(16).
           05  SETO-INSURED-NAME          PIC X(60).
           05  SETO-TREATY-REF            PIC X(12).
           05  SETO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETO-CURRENCY-CODE         PIC X(3).
           05  SETO-PORT-OF-LOADING       PIC X(5).
           05  SETO-LINE-COUNT            PIC S9(9) COMP.
           05  SETO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETO-CREATED-TS            PIC X(26).
           05  SETO-SETTLEMENT-DATE       PIC 9(8).
           05  SETO-SETTLEMENT-DATE-R REDEFINES SETO-SETTLEMENT-DATE.
               10  SETO-YYYY  PIC 9(4).
               10  SETO-MM    PIC 99.
               10  SETO-DD    PIC 99.
           05  SETO-PRIORITY              PIC S9(9) COMP.
           05  SETO-FILLER          PIC X(31).
