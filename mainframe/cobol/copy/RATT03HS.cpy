      * ==================================================================
      * COPYBOOK : RATT03HS - GULF TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT03HS.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(10).
           05  RATT-QUANTITY              PIC S9(9) COMP.
           05  RATT-LINE-COUNT            PIC S9(9) COMP.
           05  RATT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATT-PORT-OF-DISCHARGE     PIC X(5).
           05  RATT-CARGO-CLASS           PIC X(4).
           05  RATT-PORT-OF-LOADING       PIC X(5).
           05  RATT-VOYAGE-REF            PIC X(16).
           05  RATT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATT-FILLER          PIC X(32).
