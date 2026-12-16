      * ==================================================================
      * COPYBOOK : TREF07BK - IBERIA1FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF07BK.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(16).
           05  TREF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREF-PORT-OF-DISCHARGE     PIC X(5).
           05  TREF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREF-CREATED-TS            PIC X(26).
           05  TREF-VESSEL-NAME           PIC X(40).
           05  TREF-CANCELLED-FLAG        PIC X.
           05  TREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREF-FILLER          PIC X(24).
