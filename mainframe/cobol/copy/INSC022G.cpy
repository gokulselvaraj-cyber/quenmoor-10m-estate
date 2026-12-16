      * ==================================================================
      * COPYBOOK : INSC022G - AMER CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC022G.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(12).
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-QUANTITY              PIC S9(9) COMP.
           05  INSC-CONTACT-EMAIL         PIC X(80).
           05  INSC-CURRENCY-CODE         PIC X(3).
           05  INSC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-FILLER          PIC X(32).
