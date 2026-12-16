      * ==================================================================
      * COPYBOOK : SHIR074Y - NORDIC1REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR074Y.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(10).
           05  SHIR-PORT-OF-LOADING       PIC X(5).
           05  SHIR-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIR-UPDATED-TS            PIC X(26).
           05  SHIR-CREATED-BY            PIC X(12).
           05  SHIR-QUANTITY              PIC S9(9) COMP.
           05  SHIR-REMARKS               PIC X(120).
           05  SHIR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIR-COUNTRY-CODE          PIC X(2).
           05  SHIR-FILLER          PIC X(26).
