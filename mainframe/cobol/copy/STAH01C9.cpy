      * ==================================================================
      * COPYBOOK : STAH01C9 - APAC HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH01C9.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(12).
           05  STAH-CREATED-BY            PIC X(12).
           05  STAH-QUANTITY              PIC S9(9) COMP.
           05  STAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAH-LINE-COUNT            PIC S9(9) COMP.
           05  STAH-SETTLEMENT-DATE       PIC 9(8).
           05  STAH-SETTLEMENT-DATE-R REDEFINES STAH-SETTLEMENT-DATE.
               10  STAH-YYYY  PIC 9(4).
               10  STAH-MM    PIC 99.
               10  STAH-DD    PIC 99.
           05  STAH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAH-VOYAGE-REF            PIC X(16).
           05  STAH-CANCELLED-FLAG        PIC X.
           05  STAH-FILLER          PIC X(25).
