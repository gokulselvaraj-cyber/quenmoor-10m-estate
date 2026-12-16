      * ==================================================================
      * COPYBOOK : SHIM01AY - APAC MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM01AY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(16).
           05  SHIM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIM-VOYAGE-REF            PIC X(16).
           05  SHIM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIM-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIM-STATUS-CODE           PIC X(3).
           05  SHIM-QUANTITY              PIC S9(9) COMP.
           05  SHIM-PRIORITY              PIC S9(9) COMP.
           05  SHIM-FILLER          PIC X(26).
