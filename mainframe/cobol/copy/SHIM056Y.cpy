      * ==================================================================
      * COPYBOOK : SHIM056Y - EMEA1MARINE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIM056Y.
           05  SHIM-REC-TYPE        PIC X(2).
           05  SHIM-SHIPMENT-NO           PIC X(12).
           05  SHIM-MARINE-REF            PIC X(16).
           05  SHIM-PORT-OF-LOADING       PIC X(5).
           05  SHIM-CREATED-TS            PIC X(26).
           05  SHIM-LIEN-FLAG             PIC X.
           05  SHIM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIM-CREATED-BY            PIC X(12).
           05  SHIM-INSURED-NAME          PIC X(60).
           05  SHIM-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIM-PRIORITY              PIC S9(9) COMP.
           05  SHIM-LINE-COUNT            PIC S9(9) COMP.
           05  SHIM-TREATY-REF            PIC X(12).
           05  SHIM-CANCELLED-FLAG        PIC X.
           05  SHIM-FILLER          PIC X(26).
