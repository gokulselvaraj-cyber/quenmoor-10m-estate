      * ==================================================================
      * COPYBOOK : SLIH01IT - APAC HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH01IT.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(12).
           05  SLIH-TREATY-REF            PIC X(12).
           05  SLIH-CURRENCY-CODE         PIC X(3).
           05  SLIH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIH-PERIL-CODE            PIC X(4).
           05  SLIH-VESSEL-NAME           PIC X(40).
           05  SLIH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIH-SURVEYOR-REF          PIC X(12).
           05  SLIH-LINE-COUNT            PIC S9(9) COMP.
           05  SLIH-FILLER          PIC X(21).
