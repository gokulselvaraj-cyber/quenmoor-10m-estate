      * ==================================================================
      * COPYBOOK : BORP05DL - EMEA1PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP05DL.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(12).
           05  BORP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORP-VOYAGE-REF            PIC X(16).
           05  BORP-LINE-COUNT            PIC S9(9) COMP.
           05  BORP-CARGO-CLASS           PIC X(4).
           05  BORP-CONTACT-EMAIL         PIC X(80).
           05  BORP-FILLER          PIC X(25).
