      * ==================================================================
      * COPYBOOK : SHIM06AY - AMER1MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM06AY.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(12).
           05  SHIM-SETTLEMENT-DATE       PIC 9(8).
           05  SHIM-SETTLEMENT-DATE-R REDEFINES SHIM-SETTLEMENT-DATE.
               10  SHIM-YYYY  PIC 9(4).
               10  SHIM-MM    PIC 99.
               10  SHIM-DD    PIC 99.
           05  SHIM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIM-CONTACT-EMAIL         PIC X(80).
           05  SHIM-VESSEL-NAME           PIC X(40).
           05  SHIM-PORT-OF-LOADING       PIC X(5).
           05  SHIM-EXPIRY-DATE           PIC 9(8).
           05  SHIM-EXPIRY-DATE-R REDEFINES SHIM-EXPIRY-DATE.
               10  SHIM-YYYY  PIC 9(4).
               10  SHIM-MM    PIC 99.
               10  SHIM-DD    PIC 99.
           05  SHIM-FILLER          PIC X(26).
