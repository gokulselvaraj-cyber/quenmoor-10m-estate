      * ==================================================================
      * COPYBOOK : PAYT05P4 - APAC1TRANSIT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYT05P4.
           05  PAYT-REC-TYPE        PIC X(2).
           05  PAYT-PAYMENT-NO            PIC X(12).
           05  PAYT-TRANSIT-REF           PIC X(16).
           05  PAYT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYT-PRIORITY              PIC S9(9) COMP.
           05  PAYT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYT-INSURED-NAME          PIC X(60).
           05  PAYT-SETTLEMENT-DATE       PIC 9(8).
           05  PAYT-SETTLEMENT-DATE-R REDEFINES PAYT-SETTLEMENT-DATE.
               10  PAYT-YYYY  PIC 9(4).
               10  PAYT-MM    PIC 99.
               10  PAYT-DD    PIC 99.
           05  PAYT-APPROVED-FLAG         PIC X.
           05  PAYT-CARGO-CLASS           PIC X(4).
           05  PAYT-CANCELLED-FLAG        PIC X.
           05  PAYT-FILLER          PIC X(32).
