      * ==================================================================
      * COPYBOOK : PAYT02X4 - IBERIA TRANSIT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYT02X4.
           05  PAYT-REC-TYPE        PIC X(2).
           05  PAYT-PAYMENT-NO            PIC X(12).
           05  PAYT-TRANSIT-REF           PIC X(10).
           05  PAYT-REMARKS               PIC X(120).
           05  PAYT-INSURED-NAME          PIC X(60).
           05  PAYT-EFFECTIVE-DATE        PIC 9(8).
           05  PAYT-EFFECTIVE-DATE-R REDEFINES PAYT-EFFECTIVE-DATE.
               10  PAYT-YYYY  PIC 9(4).
               10  PAYT-MM    PIC 99.
               10  PAYT-DD    PIC 99.
           05  PAYT-CARGO-CLASS           PIC X(4).
           05  PAYT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYT-CURRENCY-CODE         PIC X(3).
           05  PAYT-SURVEYOR-REF          PIC X(12).
           05  PAYT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYT-FILLER          PIC X(32).
