      * ==================================================================
      * COPYBOOK : SALH02Z9 - IBERIA HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH02Z9.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(10).
           05  SALH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALH-PORT-OF-DISCHARGE     PIC X(5).
           05  SALH-INSURED-NAME          PIC X(60).
           05  SALH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALH-CREATED-BY            PIC X(12).
           05  SALH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALH-SETTLEMENT-DATE       PIC 9(8).
           05  SALH-SETTLEMENT-DATE-R REDEFINES SALH-SETTLEMENT-DATE.
               10  SALH-YYYY  PIC 9(4).
               10  SALH-MM    PIC 99.
               10  SALH-DD    PIC 99.
           05  SALH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALH-VESSEL-NAME           PIC X(40).
           05  SALH-FILLER          PIC X(37).
