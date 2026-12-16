      * ==================================================================
      * COPYBOOK : RATP03EG - GULF PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP03EG.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(12).
           05  RATP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATP-LINE-COUNT            PIC S9(9) COMP.
           05  RATP-LIEN-FLAG             PIC X.
           05  RATP-INSURED-NAME          PIC X(60).
           05  RATP-EFFECTIVE-DATE        PIC 9(8).
           05  RATP-EFFECTIVE-DATE-R REDEFINES RATP-EFFECTIVE-DATE.
               10  RATP-YYYY  PIC 9(4).
               10  RATP-MM    PIC 99.
               10  RATP-DD    PIC 99.
           05  RATP-UPDATED-TS            PIC X(26).
           05  RATP-CURRENCY-CODE         PIC X(3).
           05  RATP-VESSEL-NAME           PIC X(40).
           05  RATP-CANCELLED-FLAG        PIC X.
           05  RATP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-TREATY-REF            PIC X(12).
           05  RATP-FILLER          PIC X(32).
