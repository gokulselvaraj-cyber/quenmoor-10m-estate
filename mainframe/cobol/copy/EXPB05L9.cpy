      * ==================================================================
      * COPYBOOK : EXPB05L9 - APAC1BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB05L9.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(12).
           05  EXPB-PRIORITY              PIC S9(9) COMP.
           05  EXPB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPB-PERIL-CODE            PIC X(4).
           05  EXPB-EXPIRY-DATE           PIC 9(8).
           05  EXPB-EXPIRY-DATE-R REDEFINES EXPB-EXPIRY-DATE.
               10  EXPB-YYYY  PIC 9(4).
               10  EXPB-MM    PIC 99.
               10  EXPB-DD    PIC 99.
           05  EXPB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPB-APPROVED-FLAG         PIC X.
           05  EXPB-SETTLEMENT-DATE       PIC 9(8).
           05  EXPB-SETTLEMENT-DATE-R REDEFINES EXPB-SETTLEMENT-DATE.
               10  EXPB-YYYY  PIC 9(4).
               10  EXPB-MM    PIC 99.
               10  EXPB-DD    PIC 99.
           05  EXPB-CONTACT-EMAIL         PIC X(80).
           05  EXPB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPB-STATUS-CODE           PIC X(3).
           05  EXPB-FILLER          PIC X(37).
