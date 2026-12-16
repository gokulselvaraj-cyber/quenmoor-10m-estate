      * ==================================================================
      * COPYBOOK : RATP07UG - GULF1PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP07UG.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(16).
           05  RATP-APPROVED-FLAG         PIC X.
           05  RATP-PORT-OF-LOADING       PIC X(5).
           05  RATP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATP-UPDATED-TS            PIC X(26).
           05  RATP-PRIORITY              PIC S9(9) COMP.
           05  RATP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATP-VOYAGE-REF            PIC X(16).
           05  RATP-CREATED-BY            PIC X(12).
           05  RATP-FILLER          PIC X(32).
