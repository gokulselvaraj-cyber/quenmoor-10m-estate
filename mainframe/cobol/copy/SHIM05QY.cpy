      * ==================================================================
      * COPYBOOK : SHIM05QY - APAC1MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM05QY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(12).
           05  SHIM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIM-CONTACT-EMAIL         PIC X(80).
           05  SHIM-INSURED-NAME          PIC X(60).
           05  SHIM-TREATY-REF            PIC X(12).
           05  SHIM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIM-PRIORITY              PIC S9(9) COMP.
           05  SHIM-PORT-OF-LOADING       PIC X(5).
           05  SHIM-BROKER-REF            PIC X(14).
           05  SHIM-FILLER          PIC X(26).
