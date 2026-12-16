      * ==================================================================
      * COPYBOOK : BORM05SL - APAC1MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM05SL.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(10).
           05  BORM-CREATED-BY            PIC X(12).
           05  BORM-PORT-OF-LOADING       PIC X(5).
           05  BORM-PERIL-CODE            PIC X(4).
           05  BORM-BROKER-REF            PIC X(14).
           05  BORM-LIEN-FLAG             PIC X.
           05  BORM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORM-UPDATED-TS            PIC X(26).
           05  BORM-FILLER          PIC X(37).
