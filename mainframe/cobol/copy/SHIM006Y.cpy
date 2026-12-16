      * ==================================================================
      * COPYBOOK : SHIM006Y - MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM006Y.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(10).
           05  SHIM-PRIORITY              PIC S9(9) COMP.
           05  SHIM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIM-BROKER-REF            PIC X(14).
           05  SHIM-APPROVED-FLAG         PIC X.
           05  SHIM-LINE-COUNT            PIC S9(9) COMP.
           05  SHIM-CREATED-TS            PIC X(26).
           05  SHIM-PERIL-CODE            PIC X(4).
           05  SHIM-REMARKS               PIC X(120).
           05  SHIM-COUNTRY-CODE          PIC X(2).
           05  SHIM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIM-FILLER          PIC X(26).
