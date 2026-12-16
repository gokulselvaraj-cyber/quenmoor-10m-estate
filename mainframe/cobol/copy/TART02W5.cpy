      * ==================================================================
      * COPYBOOK : TART02W5 - IBERIA TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART02W5.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(16).
           05  TART-CREATED-TS            PIC X(26).
           05  TART-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TART-VOYAGE-REF            PIC X(16).
           05  TART-QUANTITY              PIC S9(9) COMP.
           05  TART-CURRENCY-CODE         PIC X(3).
           05  TART-STATUS-CODE           PIC X(3).
           05  TART-PRIORITY              PIC S9(9) COMP.
           05  TART-REMARKS               PIC X(120).
           05  TART-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TART-LIEN-FLAG             PIC X.
           05  TART-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TART-PORT-OF-DISCHARGE     PIC X(5).
           05  TART-FILLER          PIC X(21).
