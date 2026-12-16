      * ==================================================================
      * COPYBOOK : REFT0797 - IBERIA1TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT0797.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(10).
           05  REFT-PORT-OF-DISCHARGE     PIC X(5).
           05  REFT-INSURED-NAME          PIC X(60).
           05  REFT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFT-EXPIRY-DATE           PIC 9(8).
           05  REFT-EXPIRY-DATE-R REDEFINES REFT-EXPIRY-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-TREATY-REF            PIC X(12).
           05  REFT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-SETTLEMENT-DATE       PIC 9(8).
           05  REFT-SETTLEMENT-DATE-R REDEFINES REFT-SETTLEMENT-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-FILLER          PIC X(35).
