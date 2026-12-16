      * ==================================================================
      * COPYBOOK : PAYT0054 - TRANSIT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYT0054.
           05  PAYT-REC-TYPE        PIC X(2).
           05  PAYT-PAYMENT-NO            PIC X(12).
           05  PAYT-TRANSIT-REF           PIC X(10).
           05  PAYT-BROKER-REF            PIC X(14).
           05  PAYT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYT-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYT-CREATED-BY            PIC X(12).
           05  PAYT-VOYAGE-REF            PIC X(16).
           05  PAYT-CREATED-TS            PIC X(26).
           05  PAYT-SETTLEMENT-DATE       PIC 9(8).
           05  PAYT-SETTLEMENT-DATE-R REDEFINES PAYT-SETTLEMENT-DATE.
               10  PAYT-YYYY  PIC 9(4).
               10  PAYT-MM    PIC 99.
               10  PAYT-DD    PIC 99.
           05  PAYT-INSURED-NAME          PIC X(60).
           05  PAYT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYT-QUANTITY              PIC S9(9) COMP.
           05  PAYT-EFFECTIVE-DATE        PIC 9(8).
           05  PAYT-EFFECTIVE-DATE-R REDEFINES PAYT-EFFECTIVE-DATE.
               10  PAYT-YYYY  PIC 9(4).
               10  PAYT-MM    PIC 99.
               10  PAYT-DD    PIC 99.
           05  PAYT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYT-FILLER          PIC X(32).
