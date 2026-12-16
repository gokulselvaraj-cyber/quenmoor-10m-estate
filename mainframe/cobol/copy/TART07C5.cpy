      * ==================================================================
      * COPYBOOK : TART07C5 - IBERIA1TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART07C5.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(10).
           05  TART-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TART-BROKER-REF            PIC X(14).
           05  TART-SURVEYOR-REF          PIC X(12).
           05  TART-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TART-PORT-OF-DISCHARGE     PIC X(5).
           05  TART-VOYAGE-REF            PIC X(16).
           05  TART-VESSEL-NAME           PIC X(40).
           05  TART-CARGO-CLASS           PIC X(4).
           05  TART-PERIL-CODE            PIC X(4).
           05  TART-LIEN-FLAG             PIC X.
           05  TART-SETTLEMENT-DATE       PIC 9(8).
           05  TART-SETTLEMENT-DATE-R REDEFINES TART-SETTLEMENT-DATE.
               10  TART-YYYY  PIC 9(4).
               10  TART-MM    PIC 99.
               10  TART-DD    PIC 99.
           05  TART-FILLER          PIC X(21).
