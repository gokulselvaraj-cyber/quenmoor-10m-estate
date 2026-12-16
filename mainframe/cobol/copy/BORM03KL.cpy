      * ==================================================================
      * COPYBOOK : BORM03KL - GULF MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM03KL.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(10).
           05  BORM-PORT-OF-LOADING       PIC X(5).
           05  BORM-CONTACT-EMAIL         PIC X(80).
           05  BORM-INSURED-NAME          PIC X(60).
           05  BORM-LINE-COUNT            PIC S9(9) COMP.
           05  BORM-CARGO-CLASS           PIC X(4).
           05  BORM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORM-TREATY-REF            PIC X(12).
           05  BORM-FILLER          PIC X(37).
