      * ==================================================================
      * COPYBOOK : WARP03NB - GULF PROJECT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARP03NB.
           05  WARP-REC-TYPE        PIC X(2).
           05  WARP-WARRANTY-NO           PIC X(12).
           05  WARP-PROJECT-REF           PIC X(10).
           05  WARP-PORT-OF-LOADING       PIC X(5).
           05  WARP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARP-CANCELLED-FLAG        PIC X.
           05  WARP-EFFECTIVE-DATE        PIC 9(8).
           05  WARP-EFFECTIVE-DATE-R REDEFINES WARP-EFFECTIVE-DATE.
               10  WARP-YYYY  PIC 9(4).
               10  WARP-MM    PIC 99.
               10  WARP-DD    PIC 99.
           05  WARP-VESSEL-NAME           PIC X(40).
           05  WARP-REMARKS               PIC X(120).
           05  WARP-LIEN-FLAG             PIC X.
           05  WARP-FILLER          PIC X(39).
