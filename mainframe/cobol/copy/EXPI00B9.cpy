      * ==================================================================
      * COPYBOOK : EXPI00B9 - INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI00B9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(10).
           05  EXPI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPI-CONTACT-EMAIL         PIC X(80).
           05  EXPI-SETTLEMENT-DATE       PIC 9(8).
           05  EXPI-SETTLEMENT-DATE-R REDEFINES EXPI-SETTLEMENT-DATE.
               10  EXPI-YYYY  PIC 9(4).
               10  EXPI-MM    PIC 99.
               10  EXPI-DD    PIC 99.
           05  EXPI-EXPIRY-DATE           PIC 9(8).
           05  EXPI-EXPIRY-DATE-R REDEFINES EXPI-EXPIRY-DATE.
               10  EXPI-YYYY  PIC 9(4).
               10  EXPI-MM    PIC 99.
               10  EXPI-DD    PIC 99.
           05  EXPI-PERIL-CODE            PIC X(4).
           05  EXPI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPI-CREATED-TS            PIC X(26).
           05  EXPI-CANCELLED-FLAG        PIC X.
           05  EXPI-BROKER-REF            PIC X(14).
           05  EXPI-FILLER          PIC X(37).
