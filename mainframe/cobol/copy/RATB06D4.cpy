      * ==================================================================
      * COPYBOOK : RATB06D4 - AMER1BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB06D4.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(10).
           05  RATB-CREATED-BY            PIC X(12).
           05  RATB-INSURED-NAME          PIC X(60).
           05  RATB-PORT-OF-DISCHARGE     PIC X(5).
           05  RATB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATB-PRIORITY              PIC S9(9) COMP.
           05  RATB-EXPIRY-DATE           PIC 9(8).
           05  RATB-EXPIRY-DATE-R REDEFINES RATB-EXPIRY-DATE.
               10  RATB-YYYY  PIC 9(4).
               10  RATB-MM    PIC 99.
               10  RATB-DD    PIC 99.
           05  RATB-LIEN-FLAG             PIC X.
           05  RATB-FILLER          PIC X(32).
