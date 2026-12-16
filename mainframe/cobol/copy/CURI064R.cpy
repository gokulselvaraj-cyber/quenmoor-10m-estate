      * ==================================================================
      * COPYBOOK : CURI064R - AMER1INLAND CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURI064R.
           05  CURI-REC-TYPE        PIC X(2).
           05  CURI-CURRENCY-NO           PIC X(12).
           05  CURI-INLAND-REF            PIC X(10).
           05  CURI-BROKER-REF            PIC X(14).
           05  CURI-CURRENCY-CODE         PIC X(3).
           05  CURI-CONTACT-EMAIL         PIC X(80).
           05  CURI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURI-LIEN-FLAG             PIC X.
           05  CURI-SETTLEMENT-DATE       PIC 9(8).
           05  CURI-SETTLEMENT-DATE-R REDEFINES CURI-SETTLEMENT-DATE.
               10  CURI-YYYY  PIC 9(4).
               10  CURI-MM    PIC 99.
               10  CURI-DD    PIC 99.
           05  CURI-PORT-OF-DISCHARGE     PIC X(5).
           05  CURI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURI-FILLER          PIC X(19).
