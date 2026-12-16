      * ==================================================================
      * COPYBOOK : SHIR010Y - EMEA REINSURANCE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIR010Y.
           05  SHIR-REC-TYPE        PIC X(2).
           05  SHIR-SHIPMENT-NO           PIC X(12).
           05  SHIR-REINSURANCE-REF       PIC X(10).
           05  SHIR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIR-CREATED-BY            PIC X(12).
           05  SHIR-CREATED-TS            PIC X(26).
           05  SHIR-PERIL-CODE            PIC X(4).
           05  SHIR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIR-CURRENCY-CODE         PIC X(3).
           05  SHIR-STATUS-CODE           PIC X(3).
           05  SHIR-PORT-OF-LOADING       PIC X(5).
           05  SHIR-VESSEL-NAME           PIC X(40).
           05  SHIR-BROKER-REF            PIC X(14).
           05  SHIR-FILLER          PIC X(26).
