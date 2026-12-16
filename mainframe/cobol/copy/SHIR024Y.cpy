      * ==================================================================
      * COPYBOOK : SHIR024Y - AMER REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR024Y.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(12).
           05  SHIR-CURRENCY-CODE         PIC X(3).
           05  SHIR-SURVEYOR-REF          PIC X(12).
           05  SHIR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIR-PERIL-CODE            PIC X(4).
           05  SHIR-QUANTITY              PIC S9(9) COMP.
           05  SHIR-APPROVED-FLAG         PIC X.
           05  SHIR-CREATED-TS            PIC X(26).
           05  SHIR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIR-CARGO-CLASS           PIC X(4).
           05  SHIR-CREATED-BY            PIC X(12).
           05  SHIR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIR-PRIORITY              PIC S9(9) COMP.
           05  SHIR-FILLER          PIC X(26).
