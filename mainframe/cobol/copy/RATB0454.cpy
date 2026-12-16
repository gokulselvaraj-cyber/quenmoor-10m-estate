      * ==================================================================
      * COPYBOOK : RATB0454 - BALTIC BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB0454.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(12).
           05  RATB-EXPIRY-DATE           PIC 9(8).
           05  RATB-EXPIRY-DATE-R REDEFINES RATB-EXPIRY-DATE.
               10  RATB-YYYY  PIC 9(4).
               10  RATB-MM    PIC 99.
               10  RATB-DD    PIC 99.
           05  RATB-SETTLEMENT-DATE       PIC 9(8).
           05  RATB-SETTLEMENT-DATE-R REDEFINES RATB-SETTLEMENT-DATE.
               10  RATB-YYYY  PIC 9(4).
               10  RATB-MM    PIC 99.
               10  RATB-DD    PIC 99.
           05  RATB-VOYAGE-REF            PIC X(16).
           05  RATB-LIEN-FLAG             PIC X.
           05  RATB-CREATED-TS            PIC X(26).
           05  RATB-CREATED-BY            PIC X(12).
           05  RATB-PORT-OF-DISCHARGE     PIC X(5).
           05  RATB-PERIL-CODE            PIC X(4).
           05  RATB-COUNTRY-CODE          PIC X(2).
           05  RATB-FILLER          PIC X(32).
