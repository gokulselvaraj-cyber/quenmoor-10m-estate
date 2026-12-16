      * ==================================================================
      * COPYBOOK : STAH00S9 - EMEA HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH00S9.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(10).
           05  STAH-VESSEL-NAME           PIC X(40).
           05  STAH-UPDATED-TS            PIC X(26).
           05  STAH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAH-CANCELLED-FLAG        PIC X.
           05  STAH-STATUS-CODE           PIC X(3).
           05  STAH-EFFECTIVE-DATE        PIC 9(8).
           05  STAH-EFFECTIVE-DATE-R REDEFINES STAH-EFFECTIVE-DATE.
               10  STAH-YYYY  PIC 9(4).
               10  STAH-MM    PIC 99.
               10  STAH-DD    PIC 99.
           05  STAH-PORT-OF-DISCHARGE     PIC X(5).
           05  STAH-LINE-COUNT            PIC S9(9) COMP.
           05  STAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAH-INSURED-NAME          PIC X(60).
           05  STAH-FILLER          PIC X(25).
