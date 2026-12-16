      * ==================================================================
      * COPYBOOK : SHIM07YY - GULF1MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM07YY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(12).
           05  SHIM-STATUS-CODE           PIC X(3).
           05  SHIM-BROKER-REF            PIC X(14).
           05  SHIM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIM-UPDATED-TS            PIC X(26).
           05  SHIM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIM-PRIORITY              PIC S9(9) COMP.
           05  SHIM-SURVEYOR-REF          PIC X(12).
           05  SHIM-FILLER          PIC X(26).
