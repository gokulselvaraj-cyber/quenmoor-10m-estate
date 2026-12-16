      * ==================================================================
      * COPYBOOK : EXPB0659 - AMER1BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB0659.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(10).
           05  EXPB-CARGO-CLASS           PIC X(4).
           05  EXPB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPB-CONTACT-EMAIL         PIC X(80).
           05  EXPB-CANCELLED-FLAG        PIC X.
           05  EXPB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPB-EFFECTIVE-DATE        PIC 9(8).
           05  EXPB-EFFECTIVE-DATE-R REDEFINES EXPB-EFFECTIVE-DATE.
               10  EXPB-YYYY  PIC 9(4).
               10  EXPB-MM    PIC 99.
               10  EXPB-DD    PIC 99.
           05  EXPB-FILLER          PIC X(37).
