      * ==================================================================
      * COPYBOOK : PERP06LJ - AMER1PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP06LJ.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(16).
           05  PERP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERP-CURRENCY-CODE         PIC X(3).
           05  PERP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERP-EFFECTIVE-DATE        PIC 9(8).
           05  PERP-EFFECTIVE-DATE-R REDEFINES PERP-EFFECTIVE-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERP-CREATED-BY            PIC X(12).
           05  PERP-FILLER          PIC X(23).
