      * ==================================================================
      * COPYBOOK : PAYC021G - AMER CARGO PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYC021G.
           05  PAYC-REC-TYPE        PIC X(2).
           05  PAYC-PAYMENT-NO            PIC X(12).
           05  PAYC-CARGO-REF             PIC X(16).
           05  PAYC-EXPIRY-DATE           PIC 9(8).
           05  PAYC-EXPIRY-DATE-R REDEFINES PAYC-EXPIRY-DATE.
               10  PAYC-YYYY  PIC 9(4).
               10  PAYC-MM    PIC 99.
               10  PAYC-DD    PIC 99.
           05  PAYC-QUANTITY              PIC S9(9) COMP.
           05  PAYC-VOYAGE-REF            PIC X(16).
           05  PAYC-CONTACT-EMAIL         PIC X(80).
           05  PAYC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYC-PORT-OF-LOADING       PIC X(5).
           05  PAYC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYC-LIEN-FLAG             PIC X.
           05  PAYC-REMARKS               PIC X(120).
           05  PAYC-PRIORITY              PIC S9(9) COMP.
           05  PAYC-FILLER          PIC X(20).
