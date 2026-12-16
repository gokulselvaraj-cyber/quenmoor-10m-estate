      * ==================================================================
      * COPYBOOK : ROUB0740 - NORDIC1BROKER ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUB0740.
           05  ROUB-REC-TYPE        PIC X(2).
           05  ROUB-ROUTE-NO              PIC X(12).
           05  ROUB-BROKER-REF            PIC X(16).
           05  ROUB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUB-VOYAGE-REF            PIC X(16).
           05  ROUB-LIEN-FLAG             PIC X.
           05  ROUB-EFFECTIVE-DATE        PIC 9(8).
           05  ROUB-EFFECTIVE-DATE-R REDEFINES ROUB-EFFECTIVE-DATE.
               10  ROUB-YYYY  PIC 9(4).
               10  ROUB-MM    PIC 99.
               10  ROUB-DD    PIC 99.
           05  ROUB-APPROVED-FLAG         PIC X.
           05  ROUB-UPDATED-TS            PIC X(26).
           05  ROUB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUB-PERIL-CODE            PIC X(4).
           05  ROUB-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUB-FILLER          PIC X(16).
