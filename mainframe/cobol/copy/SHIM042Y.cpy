      * ==================================================================
      * COPYBOOK : SHIM042Y - BALTIC MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM042Y.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(16).
           05  SHIM-REMARKS               PIC X(120).
           05  SHIM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIM-VESSEL-NAME           PIC X(40).
           05  SHIM-PRIORITY              PIC S9(9) COMP.
           05  SHIM-CANCELLED-FLAG        PIC X.
           05  SHIM-VOYAGE-REF            PIC X(16).
           05  SHIM-UPDATED-TS            PIC X(26).
           05  SHIM-CARGO-CLASS           PIC X(4).
           05  SHIM-APPROVED-FLAG         PIC X.
           05  SHIM-FILLER          PIC X(26).
