      * ==================================================================
      * COPYBOOK : WARP07JB - IBERIA1PROJECT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARP07JB.
           05  WARP-REC-TYPE        PIC X(2).
           05  WARP-WARRANTY-NO           PIC X(12).
           05  WARP-PROJECT-REF           PIC X(10).
           05  WARP-COUNTRY-CODE          PIC X(2).
           05  WARP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARP-CREATED-BY            PIC X(12).
           05  WARP-CANCELLED-FLAG        PIC X.
           05  WARP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARP-PERIL-CODE            PIC X(4).
           05  WARP-SURVEYOR-REF          PIC X(12).
           05  WARP-FILLER          PIC X(39).
