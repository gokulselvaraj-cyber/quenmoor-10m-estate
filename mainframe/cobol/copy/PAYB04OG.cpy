      * ==================================================================
      * COPYBOOK : PAYB04OG - LEVANT BROKER PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYB04OG.
           05  PAYB-REC-TYPE        PIC X(2).
           05  PAYB-PAYMENT-NO            PIC X(12).
           05  PAYB-BROKER-REF            PIC X(12).
           05  PAYB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYB-EXPIRY-DATE           PIC 9(8).
           05  PAYB-EXPIRY-DATE-R REDEFINES PAYB-EXPIRY-DATE.
               10  PAYB-YYYY  PIC 9(4).
               10  PAYB-MM    PIC 99.
               10  PAYB-DD    PIC 99.
           05  PAYB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYB-STATUS-CODE           PIC X(3).
           05  PAYB-CARGO-CLASS           PIC X(4).
           05  PAYB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYB-UPDATED-TS            PIC X(26).
           05  PAYB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYB-INSURED-NAME          PIC X(60).
           05  PAYB-COUNTRY-CODE          PIC X(2).
           05  PAYB-VESSEL-NAME           PIC X(40).
           05  PAYB-CONTACT-EMAIL         PIC X(80).
           05  PAYB-FILLER          PIC X(32).
