      * ==================================================================
      * COPYBOOK : CANI00G6 - INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI00G6.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(12).
           05  CANI-CREATED-TS            PIC X(26).
           05  CANI-INSURED-NAME          PIC X(60).
           05  CANI-LINE-COUNT            PIC S9(9) COMP.
           05  CANI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANI-CONTACT-EMAIL         PIC X(80).
           05  CANI-PORT-OF-DISCHARGE     PIC X(5).
           05  CANI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANI-EXPIRY-DATE           PIC 9(8).
           05  CANI-EXPIRY-DATE-R REDEFINES CANI-EXPIRY-DATE.
               10  CANI-YYYY  PIC 9(4).
               10  CANI-MM    PIC 99.
               10  CANI-DD    PIC 99.
           05  CANI-EFFECTIVE-DATE        PIC 9(8).
           05  CANI-EFFECTIVE-DATE-R REDEFINES CANI-EFFECTIVE-DATE.
               10  CANI-YYYY  PIC 9(4).
               10  CANI-MM    PIC 99.
               10  CANI-DD    PIC 99.
           05  CANI-CURRENCY-CODE         PIC X(3).
           05  CANI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-CANCELLED-FLAG        PIC X.
           05  CANI-FILLER          PIC X(22).
