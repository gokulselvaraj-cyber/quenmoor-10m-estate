      * ==================================================================
      * COPYBOOK : TART02C5 - NORDIC TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART02C5.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(10).
           05  TART-REMARKS               PIC X(120).
           05  TART-CURRENCY-CODE         PIC X(3).
           05  TART-LIEN-FLAG             PIC X.
           05  TART-CREATED-BY            PIC X(12).
           05  TART-CANCELLED-FLAG        PIC X.
           05  TART-SURVEYOR-REF          PIC X(12).
           05  TART-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TART-VESSEL-NAME           PIC X(40).
           05  TART-QUANTITY              PIC S9(9) COMP.
           05  TART-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TART-INSURED-NAME          PIC X(60).
           05  TART-FILLER          PIC X(21).
