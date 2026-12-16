      * ==================================================================
      * COPYBOOK : PORM05KE - APAC1MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM05KE.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(10).
           05  PORM-CURRENCY-CODE         PIC X(3).
           05  PORM-CREATED-BY            PIC X(12).
           05  PORM-LINE-COUNT            PIC S9(9) COMP.
           05  PORM-APPROVED-FLAG         PIC X.
           05  PORM-REMARKS               PIC X(120).
           05  PORM-PORT-OF-LOADING       PIC X(5).
           05  PORM-EXPIRY-DATE           PIC 9(8).
           05  PORM-EXPIRY-DATE-R REDEFINES PORM-EXPIRY-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORM-INSURED-NAME          PIC X(60).
           05  PORM-FILLER          PIC X(30).
