      * ==================================================================
      * COPYBOOK : ROUB03S0 - GULF BROKER ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUB03S0.
           05  ROUB-REC-TYPE        PIC X(2).
           05  ROUB-ROUTE-NO              PIC X(12).
           05  ROUB-BROKER-REF            PIC X(10).
           05  ROUB-CREATED-BY            PIC X(12).
           05  ROUB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUB-LINE-COUNT            PIC S9(9) COMP.
           05  ROUB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUB-CREATED-TS            PIC X(26).
           05  ROUB-PRIORITY              PIC S9(9) COMP.
           05  ROUB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUB-EFFECTIVE-DATE        PIC 9(8).
           05  ROUB-EFFECTIVE-DATE-R REDEFINES ROUB-EFFECTIVE-DATE.
               10  ROUB-YYYY  PIC 9(4).
               10  ROUB-MM    PIC 99.
               10  ROUB-DD    PIC 99.
           05  ROUB-FILLER          PIC X(16).
