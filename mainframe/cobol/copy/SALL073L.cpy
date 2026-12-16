      * ==================================================================
      * COPYBOOK : SALL073L - NORDIC1LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL073L.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(12).
           05  SALL-CURRENCY-CODE         PIC X(3).
           05  SALL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALL-REMARKS               PIC X(120).
           05  SALL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALL-PORT-OF-LOADING       PIC X(5).
           05  SALL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALL-VESSEL-NAME           PIC X(40).
           05  SALL-UPDATED-TS            PIC X(26).
           05  SALL-INSURED-NAME          PIC X(60).
           05  SALL-FILLER          PIC X(25).
