      * ==================================================================
      * COPYBOOK : TART0045 - TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART0045.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(12).
           05  TART-APPROVED-FLAG         PIC X.
           05  TART-COUNTRY-CODE          PIC X(2).
           05  TART-EXPIRY-DATE           PIC 9(8).
           05  TART-EXPIRY-DATE-R REDEFINES TART-EXPIRY-DATE.
               10  TART-YYYY  PIC 9(4).
               10  TART-MM    PIC 99.
               10  TART-DD    PIC 99.
           05  TART-LINE-COUNT            PIC S9(9) COMP.
           05  TART-QUANTITY              PIC S9(9) COMP.
           05  TART-PRIORITY              PIC S9(9) COMP.
           05  TART-CONTACT-EMAIL         PIC X(80).
           05  TART-BROKER-REF            PIC X(14).
           05  TART-PORT-OF-LOADING       PIC X(5).
           05  TART-CURRENCY-CODE         PIC X(3).
           05  TART-CARGO-CLASS           PIC X(4).
           05  TART-FILLER          PIC X(21).
