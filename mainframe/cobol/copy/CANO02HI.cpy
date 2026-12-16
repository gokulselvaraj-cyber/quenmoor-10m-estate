      * ==================================================================
      * COPYBOOK : CANO02HI - NORDIC OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO02HI.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(10).
           05  CANO-APPROVED-FLAG         PIC X.
           05  CANO-QUANTITY              PIC S9(9) COMP.
           05  CANO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANO-PERIL-CODE            PIC X(4).
           05  CANO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANO-SETTLEMENT-DATE       PIC 9(8).
           05  CANO-SETTLEMENT-DATE-R REDEFINES CANO-SETTLEMENT-DATE.
               10  CANO-YYYY  PIC 9(4).
               10  CANO-MM    PIC 99.
               10  CANO-DD    PIC 99.
           05  CANO-INSURED-NAME          PIC X(60).
           05  CANO-BROKER-REF            PIC X(14).
           05  CANO-EXPIRY-DATE           PIC 9(8).
           05  CANO-EXPIRY-DATE-R REDEFINES CANO-EXPIRY-DATE.
               10  CANO-YYYY  PIC 9(4).
               10  CANO-MM    PIC 99.
               10  CANO-DD    PIC 99.
           05  CANO-CONTACT-EMAIL         PIC X(80).
           05  CANO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANO-CURRENCY-CODE         PIC X(3).
           05  CANO-FILLER          PIC X(22).
