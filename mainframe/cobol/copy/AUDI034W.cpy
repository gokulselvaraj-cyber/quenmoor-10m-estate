      * ==================================================================
      * COPYBOOK : AUDI034W - IBERIA INLAND AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDI034W.
           05  AUDI-REC-TYPE        PIC X(2).
           05  AUDI-AUDIT-NO              PIC X(12).
           05  AUDI-INLAND-REF            PIC X(12).
           05  AUDI-CURRENCY-CODE         PIC X(3).
           05  AUDI-CONTACT-EMAIL         PIC X(80).
           05  AUDI-SETTLEMENT-DATE       PIC 9(8).
           05  AUDI-SETTLEMENT-DATE-R REDEFINES AUDI-SETTLEMENT-DATE.
               10  AUDI-YYYY  PIC 9(4).
               10  AUDI-MM    PIC 99.
               10  AUDI-DD    PIC 99.
           05  AUDI-CANCELLED-FLAG        PIC X.
           05  AUDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDI-CARGO-CLASS           PIC X(4).
           05  AUDI-COUNTRY-CODE          PIC X(2).
           05  AUDI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDI-EXPIRY-DATE           PIC 9(8).
           05  AUDI-EXPIRY-DATE-R REDEFINES AUDI-EXPIRY-DATE.
               10  AUDI-YYYY  PIC 9(4).
               10  AUDI-MM    PIC 99.
               10  AUDI-DD    PIC 99.
           05  AUDI-LIEN-FLAG             PIC X.
           05  AUDI-VOYAGE-REF            PIC X(16).
           05  AUDI-FILLER          PIC X(24).
