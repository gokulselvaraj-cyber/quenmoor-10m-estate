      * ==================================================================
      * COPYBOOK : PAYB080G - GULF1BROKER PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYB080G.
           05  PAYB-REC-TYPE        PIC X(2).
           05  PAYB-PAYMENT-NO            PIC X(12).
           05  PAYB-BROKER-REF            PIC X(16).
           05  PAYB-INSURED-NAME          PIC X(60).
           05  PAYB-LIEN-FLAG             PIC X.
           05  PAYB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYB-CONTACT-EMAIL         PIC X(80).
           05  PAYB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYB-CREATED-TS            PIC X(26).
           05  PAYB-EXPIRY-DATE           PIC 9(8).
           05  PAYB-EXPIRY-DATE-R REDEFINES PAYB-EXPIRY-DATE.
               10  PAYB-YYYY  PIC 9(4).
               10  PAYB-MM    PIC 99.
               10  PAYB-DD    PIC 99.
           05  PAYB-PRIORITY              PIC S9(9) COMP.
           05  PAYB-FILLER          PIC X(32).
