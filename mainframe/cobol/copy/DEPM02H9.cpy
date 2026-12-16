      * ==================================================================
      * COPYBOOK : DEPM02H9 - NORDIC MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM02H9.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(12).
           05  DEPM-TREATY-REF            PIC X(12).
           05  DEPM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPM-LIEN-FLAG             PIC X.
           05  DEPM-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPM-EFFECTIVE-DATE        PIC 9(8).
           05  DEPM-EFFECTIVE-DATE-R REDEFINES DEPM-EFFECTIVE-DATE.
               10  DEPM-YYYY  PIC 9(4).
               10  DEPM-MM    PIC 99.
               10  DEPM-DD    PIC 99.
           05  DEPM-LINE-COUNT            PIC S9(9) COMP.
           05  DEPM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPM-CANCELLED-FLAG        PIC X.
           05  DEPM-FILLER          PIC X(37).
