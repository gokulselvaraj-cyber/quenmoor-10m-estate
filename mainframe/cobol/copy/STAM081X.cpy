      * ==================================================================
      * COPYBOOK : STAM081X - GULF1MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM081X.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(10).
           05  STAM-UPDATED-TS            PIC X(26).
           05  STAM-PORT-OF-LOADING       PIC X(5).
           05  STAM-SETTLEMENT-DATE       PIC 9(8).
           05  STAM-SETTLEMENT-DATE-R REDEFINES STAM-SETTLEMENT-DATE.
               10  STAM-YYYY  PIC 9(4).
               10  STAM-MM    PIC 99.
               10  STAM-DD    PIC 99.
           05  STAM-LIEN-FLAG             PIC X.
           05  STAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAM-BROKER-REF            PIC X(14).
           05  STAM-CARGO-CLASS           PIC X(4).
           05  STAM-CONTACT-EMAIL         PIC X(80).
           05  STAM-EFFECTIVE-DATE        PIC 9(8).
           05  STAM-EFFECTIVE-DATE-R REDEFINES STAM-EFFECTIVE-DATE.
               10  STAM-YYYY  PIC 9(4).
               10  STAM-MM    PIC 99.
               10  STAM-DD    PIC 99.
           05  STAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAM-CURRENCY-CODE         PIC X(3).
           05  STAM-QUANTITY              PIC S9(9) COMP.
           05  STAM-FILLER          PIC X(37).
