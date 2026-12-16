      * ==================================================================
      * COPYBOOK : BINO00X4 - EMEA OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO00X4.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(10).
           05  BINO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINO-CURRENCY-CODE         PIC X(3).
           05  BINO-QUANTITY              PIC S9(9) COMP.
           05  BINO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINO-CANCELLED-FLAG        PIC X.
           05  BINO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINO-STATUS-CODE           PIC X(3).
           05  BINO-CONTACT-EMAIL         PIC X(80).
           05  BINO-EXPIRY-DATE           PIC 9(8).
           05  BINO-EXPIRY-DATE-R REDEFINES BINO-EXPIRY-DATE.
               10  BINO-YYYY  PIC 9(4).
               10  BINO-MM    PIC 99.
               10  BINO-DD    PIC 99.
           05  BINO-BROKER-REF            PIC X(14).
           05  BINO-CREATED-BY            PIC X(12).
           05  BINO-INSURED-NAME          PIC X(60).
           05  BINO-FILLER          PIC X(32).
