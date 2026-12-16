      * ==================================================================
      * COPYBOOK : SHIR07OY - IBERIA1REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR07OY.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(16).
           05  SHIR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIR-EXPIRY-DATE           PIC 9(8).
           05  SHIR-EXPIRY-DATE-R REDEFINES SHIR-EXPIRY-DATE.
               10  SHIR-YYYY  PIC 9(4).
               10  SHIR-MM    PIC 99.
               10  SHIR-DD    PIC 99.
           05  SHIR-REMARKS               PIC X(120).
           05  SHIR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIR-CANCELLED-FLAG        PIC X.
           05  SHIR-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIR-CURRENCY-CODE         PIC X(3).
           05  SHIR-CREATED-BY            PIC X(12).
           05  SHIR-CARGO-CLASS           PIC X(4).
           05  SHIR-BROKER-REF            PIC X(14).
           05  SHIR-FILLER          PIC X(26).
