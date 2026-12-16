      * ==================================================================
      * COPYBOOK : PAYF03M4 - GULF FLEET PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYF03M4.
           05  PAYF-REC-TYPE        PIC X(2).
           05  PAYF-PAYMENT-NO            PIC X(12).
           05  PAYF-FLEET-REF             PIC X(10).
           05  PAYF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYF-CARGO-CLASS           PIC X(4).
           05  PAYF-PORT-OF-LOADING       PIC X(5).
           05  PAYF-INSURED-NAME          PIC X(60).
           05  PAYF-BROKER-REF            PIC X(14).
           05  PAYF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYF-LIEN-FLAG             PIC X.
           05  PAYF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYF-COUNTRY-CODE          PIC X(2).
           05  PAYF-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYF-VOYAGE-REF            PIC X(16).
           05  PAYF-EXPIRY-DATE           PIC 9(8).
           05  PAYF-EXPIRY-DATE-R REDEFINES PAYF-EXPIRY-DATE.
               10  PAYF-YYYY  PIC 9(4).
               10  PAYF-MM    PIC 99.
               10  PAYF-DD    PIC 99.
           05  PAYF-FILLER          PIC X(20).
