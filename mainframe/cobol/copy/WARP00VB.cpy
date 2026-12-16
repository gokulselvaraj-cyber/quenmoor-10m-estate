      * ==================================================================
      * COPYBOOK : WARP00VB - EMEA PROJECT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARP00VB.
           05  WARP-REC-TYPE        PIC X(2).
           05  WARP-WARRANTY-NO           PIC X(12).
           05  WARP-PROJECT-REF           PIC X(16).
           05  WARP-PERIL-CODE            PIC X(4).
           05  WARP-EFFECTIVE-DATE        PIC 9(8).
           05  WARP-EFFECTIVE-DATE-R REDEFINES WARP-EFFECTIVE-DATE.
               10  WARP-YYYY  PIC 9(4).
               10  WARP-MM    PIC 99.
               10  WARP-DD    PIC 99.
           05  WARP-APPROVED-FLAG         PIC X.
           05  WARP-SETTLEMENT-DATE       PIC 9(8).
           05  WARP-SETTLEMENT-DATE-R REDEFINES WARP-SETTLEMENT-DATE.
               10  WARP-YYYY  PIC 9(4).
               10  WARP-MM    PIC 99.
               10  WARP-DD    PIC 99.
           05  WARP-CANCELLED-FLAG        PIC X.
           05  WARP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARP-UPDATED-TS            PIC X(26).
           05  WARP-FILLER          PIC X(39).
