      * ==================================================================
      * COPYBOOK : STAH0309 - IBERIA HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH0309.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(12).
           05  STAH-PORT-OF-DISCHARGE     PIC X(5).
           05  STAH-PRIORITY              PIC S9(9) COMP.
           05  STAH-CREATED-BY            PIC X(12).
           05  STAH-EXPIRY-DATE           PIC 9(8).
           05  STAH-EXPIRY-DATE-R REDEFINES STAH-EXPIRY-DATE.
               10  STAH-YYYY  PIC 9(4).
               10  STAH-MM    PIC 99.
               10  STAH-DD    PIC 99.
           05  STAH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAH-PORT-OF-LOADING       PIC X(5).
           05  STAH-EFFECTIVE-DATE        PIC 9(8).
           05  STAH-EFFECTIVE-DATE-R REDEFINES STAH-EFFECTIVE-DATE.
               10  STAH-YYYY  PIC 9(4).
               10  STAH-MM    PIC 99.
               10  STAH-DD    PIC 99.
           05  STAH-INSURED-NAME          PIC X(60).
           05  STAH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAH-SURVEYOR-REF          PIC X(12).
           05  STAH-CANCELLED-FLAG        PIC X.
           05  STAH-FILLER          PIC X(25).
