      * ==================================================================
      * COPYBOOK : TART00O5 - EMEA TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART00O5.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(10).
           05  TART-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TART-EFFECTIVE-DATE        PIC 9(8).
           05  TART-EFFECTIVE-DATE-R REDEFINES TART-EFFECTIVE-DATE.
               10  TART-YYYY  PIC 9(4).
               10  TART-MM    PIC 99.
               10  TART-DD    PIC 99.
           05  TART-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TART-EXPIRY-DATE           PIC 9(8).
           05  TART-EXPIRY-DATE-R REDEFINES TART-EXPIRY-DATE.
               10  TART-YYYY  PIC 9(4).
               10  TART-MM    PIC 99.
               10  TART-DD    PIC 99.
           05  TART-SURVEYOR-REF          PIC X(12).
           05  TART-CURRENCY-CODE         PIC X(3).
           05  TART-BROKER-REF            PIC X(14).
           05  TART-CREATED-BY            PIC X(12).
           05  TART-LINE-COUNT            PIC S9(9) COMP.
           05  TART-FILLER          PIC X(21).
