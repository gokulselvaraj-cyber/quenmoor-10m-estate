      * ==================================================================
      * COPYBOOK : WARP033B - IBERIA PROJECT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARP033B.
           05  WARP-REC-TYPE        PIC X(2).
           05  WARP-WARRANTY-NO           PIC X(12).
           05  WARP-PROJECT-REF           PIC X(12).
           05  WARP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARP-QUANTITY              PIC S9(9) COMP.
           05  WARP-CREATED-BY            PIC X(12).
           05  WARP-APPROVED-FLAG         PIC X.
           05  WARP-LINE-COUNT            PIC S9(9) COMP.
           05  WARP-UPDATED-TS            PIC X(26).
           05  WARP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARP-PORT-OF-DISCHARGE     PIC X(5).
           05  WARP-CANCELLED-FLAG        PIC X.
           05  WARP-EFFECTIVE-DATE        PIC 9(8).
           05  WARP-EFFECTIVE-DATE-R REDEFINES WARP-EFFECTIVE-DATE.
               10  WARP-YYYY  PIC 9(4).
               10  WARP-MM    PIC 99.
               10  WARP-DD    PIC 99.
           05  WARP-FILLER          PIC X(39).
