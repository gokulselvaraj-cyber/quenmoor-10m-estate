      * ==================================================================
      * COPYBOOK : PREH00XT - EMEA HULL PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREH00XT.
           05  PREH-REC-TYPE        PIC X(2).
           05  PREH-PREMIUM-NO            PIC X(12).
           05  PREH-HULL-REF              PIC X(16).
           05  PREH-PORT-OF-DISCHARGE     PIC X(5).
           05  PREH-EXPIRY-DATE           PIC 9(8).
           05  PREH-EXPIRY-DATE-R REDEFINES PREH-EXPIRY-DATE.
               10  PREH-YYYY  PIC 9(4).
               10  PREH-MM    PIC 99.
               10  PREH-DD    PIC 99.
           05  PREH-QUANTITY              PIC S9(9) COMP.
           05  PREH-CARGO-CLASS           PIC X(4).
           05  PREH-UPDATED-TS            PIC X(26).
           05  PREH-LIEN-FLAG             PIC X.
           05  PREH-PRIORITY              PIC S9(9) COMP.
           05  PREH-CANCELLED-FLAG        PIC X.
           05  PREH-PORT-OF-LOADING       PIC X(5).
           05  PREH-CURRENCY-CODE         PIC X(3).
           05  PREH-LINE-COUNT            PIC S9(9) COMP.
           05  PREH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREH-FILLER          PIC X(33).
