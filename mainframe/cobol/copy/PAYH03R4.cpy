      * ==================================================================
      * COPYBOOK : PAYH03R4 - GULF HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH03R4.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(12).
           05  PAYH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYH-LINE-COUNT            PIC S9(9) COMP.
           05  PAYH-COUNTRY-CODE          PIC X(2).
           05  PAYH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYH-CONTACT-EMAIL         PIC X(80).
           05  PAYH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYH-CURRENCY-CODE         PIC X(3).
           05  PAYH-STATUS-CODE           PIC X(3).
           05  PAYH-EXPIRY-DATE           PIC 9(8).
           05  PAYH-EXPIRY-DATE-R REDEFINES PAYH-EXPIRY-DATE.
               10  PAYH-YYYY  PIC 9(4).
               10  PAYH-MM    PIC 99.
               10  PAYH-DD    PIC 99.
           05  PAYH-FILLER          PIC X(32).
