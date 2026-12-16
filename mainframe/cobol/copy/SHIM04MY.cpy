      * ==================================================================
      * COPYBOOK : SHIM04MY - LEVANT MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM04MY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(12).
           05  SHIM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIM-CANCELLED-FLAG        PIC X.
           05  SHIM-CURRENCY-CODE         PIC X(3).
           05  SHIM-CONTACT-EMAIL         PIC X(80).
           05  SHIM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIM-LINE-COUNT            PIC S9(9) COMP.
           05  SHIM-FILLER          PIC X(26).
