      * ==================================================================
      * COPYBOOK : ROUF06LO - AMER1FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF06LO.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(10).
           05  ROUF-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUF-VOYAGE-REF            PIC X(16).
           05  ROUF-INSURED-NAME          PIC X(60).
           05  ROUF-UPDATED-TS            PIC X(26).
           05  ROUF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUF-PERIL-CODE            PIC X(4).
           05  ROUF-CREATED-BY            PIC X(12).
           05  ROUF-EXPIRY-DATE           PIC 9(8).
           05  ROUF-EXPIRY-DATE-R REDEFINES ROUF-EXPIRY-DATE.
               10  ROUF-YYYY  PIC 9(4).
               10  ROUF-MM    PIC 99.
               10  ROUF-DD    PIC 99.
           05  ROUF-REMARKS               PIC X(120).
           05  ROUF-FILLER          PIC X(28).
