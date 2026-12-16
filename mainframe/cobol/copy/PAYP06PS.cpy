      * ==================================================================
      * COPYBOOK : PAYP06PS - NORDIC1PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP06PS.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(10).
           05  PAYP-STATUS-CODE           PIC X(3).
           05  PAYP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYP-CURRENCY-CODE         PIC X(3).
           05  PAYP-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYP-EXPIRY-DATE           PIC 9(8).
           05  PAYP-EXPIRY-DATE-R REDEFINES PAYP-EXPIRY-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-CONTACT-EMAIL         PIC X(80).
           05  PAYP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYP-VESSEL-NAME           PIC X(40).
           05  PAYP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYP-COUNTRY-CODE          PIC X(2).
           05  PAYP-FILLER          PIC X(32).
