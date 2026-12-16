      * ==================================================================
      * COPYBOOK : TART0545 - EMEA1TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART0545.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(12).
           05  TART-CONTACT-EMAIL         PIC X(80).
           05  TART-VESSEL-NAME           PIC X(40).
           05  TART-PORT-OF-DISCHARGE     PIC X(5).
           05  TART-SURVEYOR-REF          PIC X(12).
           05  TART-LINE-COUNT            PIC S9(9) COMP.
           05  TART-SETTLEMENT-DATE       PIC 9(8).
           05  TART-SETTLEMENT-DATE-R REDEFINES TART-SETTLEMENT-DATE.
               10  TART-YYYY  PIC 9(4).
               10  TART-MM    PIC 99.
               10  TART-DD    PIC 99.
           05  TART-PERIL-CODE            PIC X(4).
           05  TART-CURRENCY-CODE         PIC X(3).
           05  TART-CANCELLED-FLAG        PIC X.
           05  TART-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TART-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TART-LIEN-FLAG             PIC X.
           05  TART-FILLER          PIC X(21).
