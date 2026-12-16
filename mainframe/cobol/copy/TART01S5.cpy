      * ==================================================================
      * COPYBOOK : TART01S5 - AMER TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART01S5.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(16).
           05  TART-APPROVED-FLAG         PIC X.
           05  TART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TART-TREATY-REF            PIC X(12).
           05  TART-PRIORITY              PIC S9(9) COMP.
           05  TART-QUANTITY              PIC S9(9) COMP.
           05  TART-UPDATED-TS            PIC X(26).
           05  TART-COUNTRY-CODE          PIC X(2).
           05  TART-VESSEL-NAME           PIC X(40).
           05  TART-PORT-OF-DISCHARGE     PIC X(5).
           05  TART-VOYAGE-REF            PIC X(16).
           05  TART-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TART-SETTLEMENT-DATE       PIC 9(8).
           05  TART-SETTLEMENT-DATE-R REDEFINES TART-SETTLEMENT-DATE.
               10  TART-YYYY  PIC 9(4).
               10  TART-MM    PIC 99.
               10  TART-DD    PIC 99.
           05  TART-FILLER          PIC X(21).
