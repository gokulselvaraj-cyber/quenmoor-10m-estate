      * ==================================================================
      * COPYBOOK : RATP016G - APAC PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP016G.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(12).
           05  RATP-PORT-OF-DISCHARGE     PIC X(5).
           05  RATP-SETTLEMENT-DATE       PIC 9(8).
           05  RATP-SETTLEMENT-DATE-R REDEFINES RATP-SETTLEMENT-DATE.
               10  RATP-YYYY  PIC 9(4).
               10  RATP-MM    PIC 99.
               10  RATP-DD    PIC 99.
           05  RATP-UPDATED-TS            PIC X(26).
           05  RATP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATP-CONTACT-EMAIL         PIC X(80).
           05  RATP-LIEN-FLAG             PIC X.
           05  RATP-CANCELLED-FLAG        PIC X.
           05  RATP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-STATUS-CODE           PIC X(3).
           05  RATP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATP-FILLER          PIC X(32).
