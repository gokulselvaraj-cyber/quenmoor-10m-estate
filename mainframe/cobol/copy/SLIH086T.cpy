      * ==================================================================
      * COPYBOOK : SLIH086T - GULF1HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH086T.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(12).
           05  SLIH-QUANTITY              PIC S9(9) COMP.
           05  SLIH-EXPIRY-DATE           PIC 9(8).
           05  SLIH-EXPIRY-DATE-R REDEFINES SLIH-EXPIRY-DATE.
               10  SLIH-YYYY  PIC 9(4).
               10  SLIH-MM    PIC 99.
               10  SLIH-DD    PIC 99.
           05  SLIH-SURVEYOR-REF          PIC X(12).
           05  SLIH-SETTLEMENT-DATE       PIC 9(8).
           05  SLIH-SETTLEMENT-DATE-R REDEFINES SLIH-SETTLEMENT-DATE.
               10  SLIH-YYYY  PIC 9(4).
               10  SLIH-MM    PIC 99.
               10  SLIH-DD    PIC 99.
           05  SLIH-PRIORITY              PIC S9(9) COMP.
           05  SLIH-EFFECTIVE-DATE        PIC 9(8).
           05  SLIH-EFFECTIVE-DATE-R REDEFINES SLIH-EFFECTIVE-DATE.
               10  SLIH-YYYY  PIC 9(4).
               10  SLIH-MM    PIC 99.
               10  SLIH-DD    PIC 99.
           05  SLIH-REMARKS               PIC X(120).
           05  SLIH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIH-FILLER          PIC X(21).
