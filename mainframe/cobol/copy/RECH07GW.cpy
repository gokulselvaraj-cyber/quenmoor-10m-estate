      * ==================================================================
      * COPYBOOK : RECH07GW - IBERIA1HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH07GW.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(10).
           05  RECH-LIEN-FLAG             PIC X.
           05  RECH-PORT-OF-DISCHARGE     PIC X(5).
           05  RECH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECH-QUANTITY              PIC S9(9) COMP.
           05  RECH-CREATED-BY            PIC X(12).
           05  RECH-CONTACT-EMAIL         PIC X(80).
           05  RECH-EFFECTIVE-DATE        PIC 9(8).
           05  RECH-EFFECTIVE-DATE-R REDEFINES RECH-EFFECTIVE-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-CREATED-TS            PIC X(26).
           05  RECH-VOYAGE-REF            PIC X(16).
           05  RECH-CURRENCY-CODE         PIC X(3).
           05  RECH-INSURED-NAME          PIC X(60).
           05  RECH-LINE-COUNT            PIC S9(9) COMP.
           05  RECH-FILLER          PIC X(24).
