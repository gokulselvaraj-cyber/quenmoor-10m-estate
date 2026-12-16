      * ==================================================================
      * COPYBOOK : REFT00L7 - EMEA TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT00L7.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(10).
           05  REFT-INSURED-NAME          PIC X(60).
           05  REFT-PORT-OF-DISCHARGE     PIC X(5).
           05  REFT-STATUS-CODE           PIC X(3).
           05  REFT-CARGO-CLASS           PIC X(4).
           05  REFT-EXPIRY-DATE           PIC 9(8).
           05  REFT-EXPIRY-DATE-R REDEFINES REFT-EXPIRY-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-EFFECTIVE-DATE        PIC 9(8).
           05  REFT-EFFECTIVE-DATE-R REDEFINES REFT-EFFECTIVE-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-VOYAGE-REF            PIC X(16).
           05  REFT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-CURRENCY-CODE         PIC X(3).
           05  REFT-FILLER          PIC X(35).
