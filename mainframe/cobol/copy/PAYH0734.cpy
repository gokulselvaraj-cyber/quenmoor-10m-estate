      * ==================================================================
      * COPYBOOK : PAYH0734 - NORDIC1HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH0734.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(12).
           05  PAYH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYH-LINE-COUNT            PIC S9(9) COMP.
           05  PAYH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYH-SETTLEMENT-DATE       PIC 9(8).
           05  PAYH-SETTLEMENT-DATE-R REDEFINES PAYH-SETTLEMENT-DATE.
               10  PAYH-YYYY  PIC 9(4).
               10  PAYH-MM    PIC 99.
               10  PAYH-DD    PIC 99.
           05  PAYH-EXPIRY-DATE           PIC 9(8).
           05  PAYH-EXPIRY-DATE-R REDEFINES PAYH-EXPIRY-DATE.
               10  PAYH-YYYY  PIC 9(4).
               10  PAYH-MM    PIC 99.
               10  PAYH-DD    PIC 99.
           05  PAYH-EFFECTIVE-DATE        PIC 9(8).
           05  PAYH-EFFECTIVE-DATE-R REDEFINES PAYH-EFFECTIVE-DATE.
               10  PAYH-YYYY  PIC 9(4).
               10  PAYH-MM    PIC 99.
               10  PAYH-DD    PIC 99.
           05  PAYH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYH-FILLER          PIC X(32).
