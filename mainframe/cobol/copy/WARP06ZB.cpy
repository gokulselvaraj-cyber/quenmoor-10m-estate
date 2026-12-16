      * ==================================================================
      * COPYBOOK : WARP06ZB - NORDIC1PROJECT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARP06ZB.
           05  WARP-REC-TYPE        PIC X(2).
           05  WARP-WARRANTY-NO           PIC X(12).
           05  WARP-PROJECT-REF           PIC X(16).
           05  WARP-PERIL-CODE            PIC X(4).
           05  WARP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARP-CREATED-TS            PIC X(26).
           05  WARP-CONTACT-EMAIL         PIC X(80).
           05  WARP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARP-CANCELLED-FLAG        PIC X.
           05  WARP-VOYAGE-REF            PIC X(16).
           05  WARP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARP-BROKER-REF            PIC X(14).
           05  WARP-EFFECTIVE-DATE        PIC 9(8).
           05  WARP-EFFECTIVE-DATE-R REDEFINES WARP-EFFECTIVE-DATE.
               10  WARP-YYYY  PIC 9(4).
               10  WARP-MM    PIC 99.
               10  WARP-DD    PIC 99.
           05  WARP-VESSEL-NAME           PIC X(40).
           05  WARP-FILLER          PIC X(39).
