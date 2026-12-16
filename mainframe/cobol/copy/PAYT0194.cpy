      * ==================================================================
      * COPYBOOK : PAYT0194 - APAC TRANSIT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYT0194.
           05  PAYT-REC-TYPE        PIC X(2).
           05  PAYT-PAYMENT-NO            PIC X(12).
           05  PAYT-TRANSIT-REF           PIC X(12).
           05  PAYT-EXPIRY-DATE           PIC 9(8).
           05  PAYT-EXPIRY-DATE-R REDEFINES PAYT-EXPIRY-DATE.
               10  PAYT-YYYY  PIC 9(4).
               10  PAYT-MM    PIC 99.
               10  PAYT-DD    PIC 99.
           05  PAYT-APPROVED-FLAG         PIC X.
           05  PAYT-TREATY-REF            PIC X(12).
           05  PAYT-CURRENCY-CODE         PIC X(3).
           05  PAYT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYT-BROKER-REF            PIC X(14).
           05  PAYT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYT-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYT-REMARKS               PIC X(120).
           05  PAYT-FILLER          PIC X(32).
