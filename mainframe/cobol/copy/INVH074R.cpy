      * ==================================================================
      * COPYBOOK : INVH074R - NORDIC1HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH074R.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(12).
           05  INVH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVH-PORT-OF-DISCHARGE     PIC X(5).
           05  INVH-CARGO-CLASS           PIC X(4).
           05  INVH-QUANTITY              PIC S9(9) COMP.
           05  INVH-APPROVED-FLAG         PIC X.
           05  INVH-COUNTRY-CODE          PIC X(2).
           05  INVH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVH-BROKER-REF            PIC X(14).
           05  INVH-CONTACT-EMAIL         PIC X(80).
           05  INVH-EXPIRY-DATE           PIC 9(8).
           05  INVH-EXPIRY-DATE-R REDEFINES INVH-EXPIRY-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVH-FILLER          PIC X(19).
