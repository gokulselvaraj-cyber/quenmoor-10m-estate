      * ==================================================================
      * COPYBOOK : CLAF0871 - GULF1FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF0871.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(10).
           05  CLAF-SETTLEMENT-DATE       PIC 9(8).
           05  CLAF-SETTLEMENT-DATE-R REDEFINES CLAF-SETTLEMENT-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-REMARKS               PIC X(120).
           05  CLAF-LIEN-FLAG             PIC X.
           05  CLAF-CURRENCY-CODE         PIC X(3).
           05  CLAF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAF-PORT-OF-LOADING       PIC X(5).
           05  CLAF-FILLER          PIC X(29).
