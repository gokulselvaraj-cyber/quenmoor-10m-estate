      * ==================================================================
      * COPYBOOK : RECM082K - GULF1MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM082K.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(12).
           05  RECM-CARGO-CLASS           PIC X(4).
           05  RECM-CONTACT-EMAIL         PIC X(80).
           05  RECM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-CREATED-BY            PIC X(12).
           05  RECM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECM-FILLER          PIC X(36).
