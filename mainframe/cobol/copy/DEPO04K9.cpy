      * ==================================================================
      * COPYBOOK : DEPO04K9 - LEVANT OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO04K9.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(12).
           05  DEPO-CANCELLED-FLAG        PIC X.
           05  DEPO-CURRENCY-CODE         PIC X(3).
           05  DEPO-LIEN-FLAG             PIC X.
           05  DEPO-CREATED-TS            PIC X(26).
           05  DEPO-PERIL-CODE            PIC X(4).
           05  DEPO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPO-REMARKS               PIC X(120).
           05  DEPO-FILLER          PIC X(25).
