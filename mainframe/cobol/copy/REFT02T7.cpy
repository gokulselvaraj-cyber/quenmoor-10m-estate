      * ==================================================================
      * COPYBOOK : REFT02T7 - IBERIA TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT02T7.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(10).
           05  REFT-CARGO-CLASS           PIC X(4).
           05  REFT-CONTACT-EMAIL         PIC X(80).
           05  REFT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFT-QUANTITY              PIC S9(9) COMP.
           05  REFT-BROKER-REF            PIC X(14).
           05  REFT-CANCELLED-FLAG        PIC X.
           05  REFT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFT-EXPIRY-DATE           PIC 9(8).
           05  REFT-EXPIRY-DATE-R REDEFINES REFT-EXPIRY-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-FILLER          PIC X(35).
