      * ==================================================================
      * COPYBOOK : BINC05YS - APAC1CARGO BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINC05YS.
           05  BINC-REC-TYPE        PIC X(2).
           05  BINC-BINDER-NO             PIC X(12).
           05  BINC-CARGO-REF             PIC X(10).
           05  BINC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINC-REMARKS               PIC X(120).
           05  BINC-SETTLEMENT-DATE       PIC 9(8).
           05  BINC-SETTLEMENT-DATE-R REDEFINES BINC-SETTLEMENT-DATE.
               10  BINC-YYYY  PIC 9(4).
               10  BINC-MM    PIC 99.
               10  BINC-DD    PIC 99.
           05  BINC-QUANTITY              PIC S9(9) COMP.
           05  BINC-EXPIRY-DATE           PIC 9(8).
           05  BINC-EXPIRY-DATE-R REDEFINES BINC-EXPIRY-DATE.
               10  BINC-YYYY  PIC 9(4).
               10  BINC-MM    PIC 99.
               10  BINC-DD    PIC 99.
           05  BINC-PRIORITY              PIC S9(9) COMP.
           05  BINC-PORT-OF-DISCHARGE     PIC X(5).
           05  BINC-CREATED-BY            PIC X(12).
           05  BINC-COUNTRY-CODE          PIC X(2).
           05  BINC-TREATY-REF            PIC X(12).
           05  BINC-LIEN-FLAG             PIC X.
           05  BINC-FILLER          PIC X(20).
