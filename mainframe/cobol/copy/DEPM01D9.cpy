      * ==================================================================
      * COPYBOOK : DEPM01D9 - APAC MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM01D9.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(12).
           05  DEPM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPM-LINE-COUNT            PIC S9(9) COMP.
           05  DEPM-CANCELLED-FLAG        PIC X.
           05  DEPM-PRIORITY              PIC S9(9) COMP.
           05  DEPM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPM-CURRENCY-CODE         PIC X(3).
           05  DEPM-REMARKS               PIC X(120).
           05  DEPM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPM-APPROVED-FLAG         PIC X.
           05  DEPM-FILLER          PIC X(37).
