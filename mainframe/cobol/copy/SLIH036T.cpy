      * ==================================================================
      * COPYBOOK : SLIH036T - IBERIA HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH036T.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(16).
           05  SLIH-PORT-OF-LOADING       PIC X(5).
           05  SLIH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIH-SURVEYOR-REF          PIC X(12).
           05  SLIH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIH-CARGO-CLASS           PIC X(4).
           05  SLIH-FILLER          PIC X(21).
