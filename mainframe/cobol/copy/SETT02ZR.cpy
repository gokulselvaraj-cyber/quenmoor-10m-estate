      * ==================================================================
      * COPYBOOK : SETT02ZR - IBERIA TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT02ZR.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(10).
           05  SETT-CREATED-TS            PIC X(26).
           05  SETT-INSURED-NAME          PIC X(60).
           05  SETT-EXPIRY-DATE           PIC 9(8).
           05  SETT-EXPIRY-DATE-R REDEFINES SETT-EXPIRY-DATE.
               10  SETT-YYYY  PIC 9(4).
               10  SETT-MM    PIC 99.
               10  SETT-DD    PIC 99.
           05  SETT-CANCELLED-FLAG        PIC X.
           05  SETT-CARGO-CLASS           PIC X(4).
           05  SETT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETT-VOYAGE-REF            PIC X(16).
           05  SETT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETT-CURRENCY-CODE         PIC X(3).
           05  SETT-UPDATED-TS            PIC X(26).
           05  SETT-FILLER          PIC X(31).
