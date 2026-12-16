      * ==================================================================
      * COPYBOOK : VOYH02A0 - NORDIC HULL VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYH02A0.
           05  VOYH-REC-TYPE        PIC X(2).
           05  VOYH-VOYAGE-NO             PIC X(12).
           05  VOYH-HULL-REF              PIC X(12).
           05  VOYH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYH-CARGO-CLASS           PIC X(4).
           05  VOYH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYH-CURRENCY-CODE         PIC X(3).
           05  VOYH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYH-FILLER          PIC X(16).
