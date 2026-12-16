      * ==================================================================
      * COPYBOOK : STAH06C9 - AMER1HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH06C9.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(10).
           05  STAH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAH-LINE-COUNT            PIC S9(9) COMP.
           05  STAH-REMARKS               PIC X(120).
           05  STAH-PRIORITY              PIC S9(9) COMP.
           05  STAH-VOYAGE-REF            PIC X(16).
           05  STAH-PORT-OF-DISCHARGE     PIC X(5).
           05  STAH-COUNTRY-CODE          PIC X(2).
           05  STAH-UPDATED-TS            PIC X(26).
           05  STAH-SETTLEMENT-DATE       PIC 9(8).
           05  STAH-SETTLEMENT-DATE-R REDEFINES STAH-SETTLEMENT-DATE.
               10  STAH-YYYY  PIC 9(4).
               10  STAH-MM    PIC 99.
               10  STAH-DD    PIC 99.
           05  STAH-FILLER          PIC X(25).
