      * ==================================================================
      * COPYBOOK : BORF05LX - APAC1FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF05LX.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(12).
           05  BORF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORF-COUNTRY-CODE          PIC X(2).
           05  BORF-VESSEL-NAME           PIC X(40).
           05  BORF-QUANTITY              PIC S9(9) COMP.
           05  BORF-CARGO-CLASS           PIC X(4).
           05  BORF-LINE-COUNT            PIC S9(9) COMP.
           05  BORF-STATUS-CODE           PIC X(3).
           05  BORF-PORT-OF-DISCHARGE     PIC X(5).
           05  BORF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORF-FILLER          PIC X(37).
