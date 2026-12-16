      * ==================================================================
      * COPYBOOK : PREI03T5 - GULF INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI03T5.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(12).
           05  PREI-PORT-OF-LOADING       PIC X(5).
           05  PREI-INSURED-NAME          PIC X(60).
           05  PREI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREI-CURRENCY-CODE         PIC X(3).
           05  PREI-LIEN-FLAG             PIC X.
           05  PREI-EXPIRY-DATE           PIC 9(8).
           05  PREI-EXPIRY-DATE-R REDEFINES PREI-EXPIRY-DATE.
               10  PREI-YYYY  PIC 9(4).
               10  PREI-MM    PIC 99.
               10  PREI-DD    PIC 99.
           05  PREI-SETTLEMENT-DATE       PIC 9(8).
           05  PREI-SETTLEMENT-DATE-R REDEFINES PREI-SETTLEMENT-DATE.
               10  PREI-YYYY  PIC 9(4).
               10  PREI-MM    PIC 99.
               10  PREI-DD    PIC 99.
           05  PREI-VOYAGE-REF            PIC X(16).
           05  PREI-FILLER          PIC X(33).
