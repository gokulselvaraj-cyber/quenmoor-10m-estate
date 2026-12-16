      * ==================================================================
      * COPYBOOK : HOLM06TZ - NORDIC1MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM06TZ.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(10).
           05  HOLM-CREATED-BY            PIC X(12).
           05  HOLM-SETTLEMENT-DATE       PIC 9(8).
           05  HOLM-SETTLEMENT-DATE-R REDEFINES HOLM-SETTLEMENT-DATE.
               10  HOLM-YYYY  PIC 9(4).
               10  HOLM-MM    PIC 99.
               10  HOLM-DD    PIC 99.
           05  HOLM-BROKER-REF            PIC X(14).
           05  HOLM-VOYAGE-REF            PIC X(16).
           05  HOLM-CURRENCY-CODE         PIC X(3).
           05  HOLM-CONTACT-EMAIL         PIC X(80).
           05  HOLM-CREATED-TS            PIC X(26).
           05  HOLM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLM-QUANTITY              PIC S9(9) COMP.
           05  HOLM-EXPIRY-DATE           PIC 9(8).
           05  HOLM-EXPIRY-DATE-R REDEFINES HOLM-EXPIRY-DATE.
               10  HOLM-YYYY  PIC 9(4).
               10  HOLM-MM    PIC 99.
               10  HOLM-DD    PIC 99.
           05  HOLM-FILLER          PIC X(39).
