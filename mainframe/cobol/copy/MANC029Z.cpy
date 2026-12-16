      * ==================================================================
      * COPYBOOK : MANC029Z - NORDIC CARGO MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANC029Z.
           05  MANC-REC-TYPE        PIC X(2).
           05  MANC-MANIFEST-NO           PIC X(12).
           05  MANC-CARGO-REF             PIC X(16).
           05  MANC-CURRENCY-CODE         PIC X(3).
           05  MANC-BROKER-REF            PIC X(14).
           05  MANC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANC-QUANTITY              PIC S9(9) COMP.
           05  MANC-CANCELLED-FLAG        PIC X.
           05  MANC-CREATED-BY            PIC X(12).
           05  MANC-APPROVED-FLAG         PIC X.
           05  MANC-UPDATED-TS            PIC X(26).
           05  MANC-INSURED-NAME          PIC X(60).
           05  MANC-LIEN-FLAG             PIC X.
           05  MANC-EXPIRY-DATE           PIC 9(8).
           05  MANC-EXPIRY-DATE-R REDEFINES MANC-EXPIRY-DATE.
               10  MANC-YYYY  PIC 9(4).
               10  MANC-MM    PIC 99.
               10  MANC-DD    PIC 99.
           05  MANC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANC-FILLER          PIC X(39).
