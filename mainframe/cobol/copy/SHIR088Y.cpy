      * ==================================================================
      * COPYBOOK : SHIR088Y - GULF1REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR088Y.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(10).
           05  SHIR-UPDATED-TS            PIC X(26).
           05  SHIR-COUNTRY-CODE          PIC X(2).
           05  SHIR-PORT-OF-LOADING       PIC X(5).
           05  SHIR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIR-CONTACT-EMAIL         PIC X(80).
           05  SHIR-VESSEL-NAME           PIC X(40).
           05  SHIR-REMARKS               PIC X(120).
           05  SHIR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIR-CURRENCY-CODE         PIC X(3).
           05  SHIR-CARGO-CLASS           PIC X(4).
           05  SHIR-FILLER          PIC X(26).
