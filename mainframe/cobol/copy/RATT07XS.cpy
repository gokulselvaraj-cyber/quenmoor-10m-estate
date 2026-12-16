      * ==================================================================
      * COPYBOOK : RATT07XS - GULF1TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT07XS.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(16).
           05  RATT-PERIL-CODE            PIC X(4).
           05  RATT-LIEN-FLAG             PIC X.
           05  RATT-PORT-OF-DISCHARGE     PIC X(5).
           05  RATT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATT-UPDATED-TS            PIC X(26).
           05  RATT-CONTACT-EMAIL         PIC X(80).
           05  RATT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATT-BROKER-REF            PIC X(14).
           05  RATT-INSURED-NAME          PIC X(60).
           05  RATT-EFFECTIVE-DATE        PIC 9(8).
           05  RATT-EFFECTIVE-DATE-R REDEFINES RATT-EFFECTIVE-DATE.
               10  RATT-YYYY  PIC 9(4).
               10  RATT-MM    PIC 99.
               10  RATT-DD    PIC 99.
           05  RATT-FILLER          PIC X(32).
