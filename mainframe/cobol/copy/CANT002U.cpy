      * ==================================================================
      * COPYBOOK : CANT002U - TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT002U.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(10).
           05  CANT-INSURED-NAME          PIC X(60).
           05  CANT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANT-SETTLEMENT-DATE       PIC 9(8).
           05  CANT-SETTLEMENT-DATE-R REDEFINES CANT-SETTLEMENT-DATE.
               10  CANT-YYYY  PIC 9(4).
               10  CANT-MM    PIC 99.
               10  CANT-DD    PIC 99.
           05  CANT-PORT-OF-LOADING       PIC X(5).
           05  CANT-CREATED-BY            PIC X(12).
           05  CANT-PORT-OF-DISCHARGE     PIC X(5).
           05  CANT-REMARKS               PIC X(120).
           05  CANT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANT-CURRENCY-CODE         PIC X(3).
           05  CANT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANT-FILLER          PIC X(22).
