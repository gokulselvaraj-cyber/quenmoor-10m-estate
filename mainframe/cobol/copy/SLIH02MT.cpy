      * ==================================================================
      * COPYBOOK : SLIH02MT - NORDIC HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH02MT.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(12).
           05  SLIH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIH-REMARKS               PIC X(120).
           05  SLIH-INSURED-NAME          PIC X(60).
           05  SLIH-BROKER-REF            PIC X(14).
           05  SLIH-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIH-QUANTITY              PIC S9(9) COMP.
           05  SLIH-LINE-COUNT            PIC S9(9) COMP.
           05  SLIH-FILLER          PIC X(21).
