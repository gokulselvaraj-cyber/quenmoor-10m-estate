      * ==================================================================
      * COPYBOOK : SHIF078A - IBERIA1FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF078A.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(12).
           05  SHIF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIF-VOYAGE-REF            PIC X(16).
           05  SHIF-UPDATED-TS            PIC X(26).
           05  SHIF-QUANTITY              PIC S9(9) COMP.
           05  SHIF-PRIORITY              PIC S9(9) COMP.
           05  SHIF-CARGO-CLASS           PIC X(4).
           05  SHIF-CURRENCY-CODE         PIC X(3).
           05  SHIF-PERIL-CODE            PIC X(4).
           05  SHIF-FILLER          PIC X(26).
