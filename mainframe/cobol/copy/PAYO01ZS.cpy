      * ==================================================================
      * COPYBOOK : PAYO01ZS - AMER OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO01ZS.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(12).
           05  PAYO-INSURED-NAME          PIC X(60).
           05  PAYO-CONTACT-EMAIL         PIC X(80).
           05  PAYO-REMARKS               PIC X(120).
           05  PAYO-SURVEYOR-REF          PIC X(12).
           05  PAYO-PRIORITY              PIC S9(9) COMP.
           05  PAYO-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYO-CARGO-CLASS           PIC X(4).
           05  PAYO-PORT-OF-LOADING       PIC X(5).
           05  PAYO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYO-SETTLEMENT-DATE       PIC 9(8).
           05  PAYO-SETTLEMENT-DATE-R REDEFINES PAYO-SETTLEMENT-DATE.
               10  PAYO-YYYY  PIC 9(4).
               10  PAYO-MM    PIC 99.
               10  PAYO-DD    PIC 99.
           05  PAYO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYO-FILLER          PIC X(32).
