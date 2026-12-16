      * ==================================================================
      * COPYBOOK : PAYT01T4 - AMER TRANSIT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYT01T4.
           05  PAYT-REC-TYPE        PIC X(2).
           05  PAYT-PAYMENT-NO            PIC X(12).
           05  PAYT-TRANSIT-REF           PIC X(10).
           05  PAYT-SETTLEMENT-DATE       PIC 9(8).
           05  PAYT-SETTLEMENT-DATE-R REDEFINES PAYT-SETTLEMENT-DATE.
               10  PAYT-YYYY  PIC 9(4).
               10  PAYT-MM    PIC 99.
               10  PAYT-DD    PIC 99.
           05  PAYT-TREATY-REF            PIC X(12).
           05  PAYT-CREATED-TS            PIC X(26).
           05  PAYT-CURRENCY-CODE         PIC X(3).
           05  PAYT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYT-VOYAGE-REF            PIC X(16).
           05  PAYT-CANCELLED-FLAG        PIC X.
           05  PAYT-BROKER-REF            PIC X(14).
           05  PAYT-EFFECTIVE-DATE        PIC 9(8).
           05  PAYT-EFFECTIVE-DATE-R REDEFINES PAYT-EFFECTIVE-DATE.
               10  PAYT-YYYY  PIC 9(4).
               10  PAYT-MM    PIC 99.
               10  PAYT-DD    PIC 99.
           05  PAYT-FILLER          PIC X(32).
