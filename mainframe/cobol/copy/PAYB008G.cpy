      * ==================================================================
      * COPYBOOK : PAYB008G - BROKER PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYB008G.
           05  PAYB-REC-TYPE        PIC X(2).
           05  PAYB-PAYMENT-NO            PIC X(12).
           05  PAYB-BROKER-REF            PIC X(16).
           05  PAYB-PORT-OF-LOADING       PIC X(5).
           05  PAYB-QUANTITY              PIC S9(9) COMP.
           05  PAYB-INSURED-NAME          PIC X(60).
           05  PAYB-SETTLEMENT-DATE       PIC 9(8).
           05  PAYB-SETTLEMENT-DATE-R REDEFINES PAYB-SETTLEMENT-DATE.
               10  PAYB-YYYY  PIC 9(4).
               10  PAYB-MM    PIC 99.
               10  PAYB-DD    PIC 99.
           05  PAYB-UPDATED-TS            PIC X(26).
           05  PAYB-COUNTRY-CODE          PIC X(2).
           05  PAYB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYB-PERIL-CODE            PIC X(4).
           05  PAYB-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYB-EFFECTIVE-DATE        PIC 9(8).
           05  PAYB-EFFECTIVE-DATE-R REDEFINES PAYB-EFFECTIVE-DATE.
               10  PAYB-YYYY  PIC 9(4).
               10  PAYB-MM    PIC 99.
               10  PAYB-DD    PIC 99.
           05  PAYB-LIEN-FLAG             PIC X.
           05  PAYB-FILLER          PIC X(32).
