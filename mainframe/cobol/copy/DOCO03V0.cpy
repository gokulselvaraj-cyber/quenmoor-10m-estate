      * ==================================================================
      * COPYBOOK : DOCO03V0 - GULF OFFSHORE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCO03V0.
           05  DOCO-REC-TYPE        PIC X(2).
           05  DOCO-DOCUMENT-NO           PIC X(12).
           05  DOCO-OFFSHORE-REF          PIC X(12).
           05  DOCO-PORT-OF-LOADING       PIC X(5).
           05  DOCO-SETTLEMENT-DATE       PIC 9(8).
           05  DOCO-SETTLEMENT-DATE-R REDEFINES DOCO-SETTLEMENT-DATE.
               10  DOCO-YYYY  PIC 9(4).
               10  DOCO-MM    PIC 99.
               10  DOCO-DD    PIC 99.
           05  DOCO-BROKER-REF            PIC X(14).
           05  DOCO-CONTACT-EMAIL         PIC X(80).
           05  DOCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCO-QUANTITY              PIC S9(9) COMP.
           05  DOCO-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCO-UPDATED-TS            PIC X(26).
           05  DOCO-FILLER          PIC X(28).
