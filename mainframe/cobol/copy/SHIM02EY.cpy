      * ==================================================================
      * COPYBOOK : SHIM02EY - NORDIC MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM02EY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(10).
           05  SHIM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIM-SURVEYOR-REF          PIC X(12).
           05  SHIM-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIM-STATUS-CODE           PIC X(3).
           05  SHIM-PRIORITY              PIC S9(9) COMP.
           05  SHIM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIM-APPROVED-FLAG         PIC X.
           05  SHIM-TREATY-REF            PIC X(12).
           05  SHIM-REMARKS               PIC X(120).
           05  SHIM-FILLER          PIC X(26).
