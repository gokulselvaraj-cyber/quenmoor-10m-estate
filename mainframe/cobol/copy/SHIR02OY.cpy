      * ==================================================================
      * COPYBOOK : SHIR02OY - NORDIC REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR02OY.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(16).
           05  SHIR-EXPIRY-DATE           PIC 9(8).
           05  SHIR-EXPIRY-DATE-R REDEFINES SHIR-EXPIRY-DATE.
               10  SHIR-YYYY  PIC 9(4).
               10  SHIR-MM    PIC 99.
               10  SHIR-DD    PIC 99.
           05  SHIR-VOYAGE-REF            PIC X(16).
           05  SHIR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIR-QUANTITY              PIC S9(9) COMP.
           05  SHIR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIR-UPDATED-TS            PIC X(26).
           05  SHIR-FILLER          PIC X(26).
