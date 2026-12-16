      * ==================================================================
      * COPYBOOK : BORM02GL - NORDIC MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM02GL.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(16).
           05  BORM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORM-PORT-OF-DISCHARGE     PIC X(5).
           05  BORM-SETTLEMENT-DATE       PIC 9(8).
           05  BORM-SETTLEMENT-DATE-R REDEFINES BORM-SETTLEMENT-DATE.
               10  BORM-YYYY  PIC 9(4).
               10  BORM-MM    PIC 99.
               10  BORM-DD    PIC 99.
           05  BORM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORM-SURVEYOR-REF          PIC X(12).
           05  BORM-CANCELLED-FLAG        PIC X.
           05  BORM-FILLER          PIC X(37).
