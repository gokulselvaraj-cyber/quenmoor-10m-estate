      * ==================================================================
      * COPYBOOK : SLIH06IT - AMER1HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH06IT.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(12).
           05  SLIH-QUANTITY              PIC S9(9) COMP.
           05  SLIH-CANCELLED-FLAG        PIC X.
           05  SLIH-VOYAGE-REF            PIC X(16).
           05  SLIH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIH-INSURED-NAME          PIC X(60).
           05  SLIH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIH-FILLER          PIC X(21).
