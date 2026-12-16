      * ==================================================================
      * COPYBOOK : COMB06TI - NORDIC1BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB06TI.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(16).
           05  COMB-CONTACT-EMAIL         PIC X(80).
           05  COMB-CANCELLED-FLAG        PIC X.
           05  COMB-CURRENCY-CODE         PIC X(3).
           05  COMB-EFFECTIVE-DATE        PIC 9(8).
           05  COMB-EFFECTIVE-DATE-R REDEFINES COMB-EFFECTIVE-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-PORT-OF-DISCHARGE     PIC X(5).
           05  COMB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMB-LIEN-FLAG             PIC X.
           05  COMB-INSURED-NAME          PIC X(60).
           05  COMB-FILLER          PIC X(22).
