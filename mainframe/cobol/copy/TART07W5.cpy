      * ==================================================================
      * COPYBOOK : TART07W5 - GULF1TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART07W5.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(12).
           05  TART-CARGO-CLASS           PIC X(4).
           05  TART-SURVEYOR-REF          PIC X(12).
           05  TART-QUANTITY              PIC S9(9) COMP.
           05  TART-PORT-OF-DISCHARGE     PIC X(5).
           05  TART-INSURED-NAME          PIC X(60).
           05  TART-VESSEL-NAME           PIC X(40).
           05  TART-PERIL-CODE            PIC X(4).
           05  TART-LIEN-FLAG             PIC X.
           05  TART-VOYAGE-REF            PIC X(16).
           05  TART-FILLER          PIC X(21).
