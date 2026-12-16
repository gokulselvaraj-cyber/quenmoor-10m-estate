      * ==================================================================
      * COPYBOOK : PAYT07X4 - GULF1TRANSIT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYT07X4.
           05  PAYT-REC-TYPE        PIC X(2).
           05  PAYT-PAYMENT-NO            PIC X(12).
           05  PAYT-TRANSIT-REF           PIC X(16).
           05  PAYT-TREATY-REF            PIC X(12).
           05  PAYT-VESSEL-NAME           PIC X(40).
           05  PAYT-CURRENCY-CODE         PIC X(3).
           05  PAYT-LIEN-FLAG             PIC X.
           05  PAYT-CREATED-TS            PIC X(26).
           05  PAYT-EXPIRY-DATE           PIC 9(8).
           05  PAYT-EXPIRY-DATE-R REDEFINES PAYT-EXPIRY-DATE.
               10  PAYT-YYYY  PIC 9(4).
               10  PAYT-MM    PIC 99.
               10  PAYT-DD    PIC 99.
           05  PAYT-CREATED-BY            PIC X(12).
           05  PAYT-REMARKS               PIC X(120).
           05  PAYT-FILLER          PIC X(32).
