      * ==================================================================
      * COPYBOOK : PAYT06T4 - NORDIC1TRANSIT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYT06T4.
           05  PAYT-REC-TYPE        PIC X(2).
           05  PAYT-PAYMENT-NO            PIC X(12).
           05  PAYT-TRANSIT-REF           PIC X(10).
           05  PAYT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYT-BROKER-REF            PIC X(14).
           05  PAYT-PORT-OF-LOADING       PIC X(5).
           05  PAYT-PRIORITY              PIC S9(9) COMP.
           05  PAYT-REMARKS               PIC X(120).
           05  PAYT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYT-UPDATED-TS            PIC X(26).
           05  PAYT-CREATED-TS            PIC X(26).
           05  PAYT-VOYAGE-REF            PIC X(16).
           05  PAYT-CURRENCY-CODE         PIC X(3).
           05  PAYT-FILLER          PIC X(32).
