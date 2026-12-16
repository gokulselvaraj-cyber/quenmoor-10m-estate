      * ==================================================================
      * COPYBOOK : MANC06PZ - NORDIC1CARGO MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANC06PZ.
           05  MANC-REC-TYPE        PIC X(2).
           05  MANC-MANIFEST-NO           PIC X(12).
           05  MANC-CARGO-REF             PIC X(16).
           05  MANC-PORT-OF-DISCHARGE     PIC X(5).
           05  MANC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANC-CREATED-TS            PIC X(26).
           05  MANC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANC-APPROVED-FLAG         PIC X.
           05  MANC-LINE-COUNT            PIC S9(9) COMP.
           05  MANC-BROKER-REF            PIC X(14).
           05  MANC-CREATED-BY            PIC X(12).
           05  MANC-VOYAGE-REF            PIC X(16).
           05  MANC-FILLER          PIC X(39).
