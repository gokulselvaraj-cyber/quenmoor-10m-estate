      * ==================================================================
      * COPYBOOK : RESF04LJ - LEVANT FLEET RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESF04LJ.
           05  RESF-REC-TYPE        PIC X(2).
           05  RESF-RESERVE-NO            PIC X(12).
           05  RESF-FLEET-REF             PIC X(10).
           05  RESF-EFFECTIVE-DATE        PIC 9(8).
           05  RESF-EFFECTIVE-DATE-R REDEFINES RESF-EFFECTIVE-DATE.
               10  RESF-YYYY  PIC 9(4).
               10  RESF-MM    PIC 99.
               10  RESF-DD    PIC 99.
           05  RESF-VOYAGE-REF            PIC X(16).
           05  RESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESF-LINE-COUNT            PIC S9(9) COMP.
           05  RESF-FILLER          PIC X(23).
