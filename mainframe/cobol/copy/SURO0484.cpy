      * ==================================================================
      * COPYBOOK : SURO0484 - BALTIC OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO0484.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(10).
           05  SURO-SETTLEMENT-DATE       PIC 9(8).
           05  SURO-SETTLEMENT-DATE-R REDEFINES SURO-SETTLEMENT-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-PRIORITY              PIC S9(9) COMP.
           05  SURO-PORT-OF-DISCHARGE     PIC X(5).
           05  SURO-VOYAGE-REF            PIC X(16).
           05  SURO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURO-SURVEYOR-REF          PIC X(12).
           05  SURO-LIEN-FLAG             PIC X.
           05  SURO-PORT-OF-LOADING       PIC X(5).
           05  SURO-CREATED-TS            PIC X(26).
           05  SURO-PERIL-CODE            PIC X(4).
           05  SURO-FILLER          PIC X(20).
