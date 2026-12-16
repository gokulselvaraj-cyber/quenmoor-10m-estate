      * ==================================================================
      * COPYBOOK : SETT057R - EMEA1TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT057R.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(12).
           05  SETT-CREATED-TS            PIC X(26).
           05  SETT-EXPIRY-DATE           PIC 9(8).
           05  SETT-EXPIRY-DATE-R REDEFINES SETT-EXPIRY-DATE.
               10  SETT-YYYY  PIC 9(4).
               10  SETT-MM    PIC 99.
               10  SETT-DD    PIC 99.
           05  SETT-PERIL-CODE            PIC X(4).
           05  SETT-PRIORITY              PIC S9(9) COMP.
           05  SETT-QUANTITY              PIC S9(9) COMP.
           05  SETT-PORT-OF-DISCHARGE     PIC X(5).
           05  SETT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETT-UPDATED-TS            PIC X(26).
           05  SETT-BROKER-REF            PIC X(14).
           05  SETT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETT-FILLER          PIC X(31).
