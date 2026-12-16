      * ==================================================================
      * COPYBOOK : SHIM03IY - GULF MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM03IY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(12).
           05  SHIM-APPROVED-FLAG         PIC X.
           05  SHIM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIM-LIEN-FLAG             PIC X.
           05  SHIM-PRIORITY              PIC S9(9) COMP.
           05  SHIM-STATUS-CODE           PIC X(3).
           05  SHIM-COUNTRY-CODE          PIC X(2).
           05  SHIM-VESSEL-NAME           PIC X(40).
           05  SHIM-QUANTITY              PIC S9(9) COMP.
           05  SHIM-UPDATED-TS            PIC X(26).
           05  SHIM-CURRENCY-CODE         PIC X(3).
           05  SHIM-LINE-COUNT            PIC S9(9) COMP.
           05  SHIM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIM-FILLER          PIC X(26).
