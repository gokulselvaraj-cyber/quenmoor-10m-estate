      * ==================================================================
      * COPYBOOK : REST064J - AMER1TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST064J.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(10).
           05  REST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REST-VOYAGE-REF            PIC X(16).
           05  REST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REST-PORT-OF-DISCHARGE     PIC X(5).
           05  REST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REST-EXPIRY-DATE           PIC 9(8).
           05  REST-EXPIRY-DATE-R REDEFINES REST-EXPIRY-DATE.
               10  REST-YYYY  PIC 9(4).
               10  REST-MM    PIC 99.
               10  REST-DD    PIC 99.
           05  REST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REST-UPDATED-TS            PIC X(26).
           05  REST-CREATED-TS            PIC X(26).
           05  REST-BROKER-REF            PIC X(14).
           05  REST-LIEN-FLAG             PIC X.
           05  REST-FILLER          PIC X(35).
