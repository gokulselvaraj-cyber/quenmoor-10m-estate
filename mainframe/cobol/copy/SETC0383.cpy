      * ==================================================================
      * COPYBOOK : SETC0383 - IBERIA CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC0383.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(10).
           05  SETC-VOYAGE-REF            PIC X(16).
           05  SETC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETC-CURRENCY-CODE         PIC X(3).
           05  SETC-VESSEL-NAME           PIC X(40).
           05  SETC-PORT-OF-LOADING       PIC X(5).
           05  SETC-PORT-OF-DISCHARGE     PIC X(5).
           05  SETC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETC-FILLER          PIC X(19).
