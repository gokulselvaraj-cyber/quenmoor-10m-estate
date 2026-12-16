      * ==================================================================
      * COPYBOOK : SLIH022T - AMER HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH022T.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(10).
           05  SLIH-CREATED-BY            PIC X(12).
           05  SLIH-LINE-COUNT            PIC S9(9) COMP.
           05  SLIH-SETTLEMENT-DATE       PIC 9(8).
           05  SLIH-SETTLEMENT-DATE-R REDEFINES SLIH-SETTLEMENT-DATE.
               10  SLIH-YYYY  PIC 9(4).
               10  SLIH-MM    PIC 99.
               10  SLIH-DD    PIC 99.
           05  SLIH-INSURED-NAME          PIC X(60).
           05  SLIH-VOYAGE-REF            PIC X(16).
           05  SLIH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIH-SURVEYOR-REF          PIC X(12).
           05  SLIH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIH-FILLER          PIC X(21).
