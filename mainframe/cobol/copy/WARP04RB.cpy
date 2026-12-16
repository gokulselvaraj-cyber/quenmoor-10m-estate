      * ==================================================================
      * COPYBOOK : WARP04RB - LEVANT PROJECT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARP04RB.
           05  WARP-REC-TYPE        PIC X(2).
           05  WARP-WARRANTY-NO           PIC X(12).
           05  WARP-PROJECT-REF           PIC X(10).
           05  WARP-EXPIRY-DATE           PIC 9(8).
           05  WARP-EXPIRY-DATE-R REDEFINES WARP-EXPIRY-DATE.
               10  WARP-YYYY  PIC 9(4).
               10  WARP-MM    PIC 99.
               10  WARP-DD    PIC 99.
           05  WARP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARP-INSURED-NAME          PIC X(60).
           05  WARP-VOYAGE-REF            PIC X(16).
           05  WARP-CREATED-BY            PIC X(12).
           05  WARP-PORT-OF-LOADING       PIC X(5).
           05  WARP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARP-PERIL-CODE            PIC X(4).
           05  WARP-REMARKS               PIC X(120).
           05  WARP-FILLER          PIC X(39).
