      * ==================================================================
      * COPYBOOK : BINT006G - TRANSIT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINT006G.
           05  BINT-REC-TYPE        PIC X(2).
           05  BINT-BINDER-NO             PIC X(12).
           05  BINT-TRANSIT-REF           PIC X(10).
           05  BINT-PRIORITY              PIC S9(9) COMP.
           05  BINT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINT-LINE-COUNT            PIC S9(9) COMP.
           05  BINT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINT-TREATY-REF            PIC X(12).
           05  BINT-EXPIRY-DATE           PIC 9(8).
           05  BINT-EXPIRY-DATE-R REDEFINES BINT-EXPIRY-DATE.
               10  BINT-YYYY  PIC 9(4).
               10  BINT-MM    PIC 99.
               10  BINT-DD    PIC 99.
           05  BINT-CONTACT-EMAIL         PIC X(80).
           05  BINT-LIEN-FLAG             PIC X.
           05  BINT-COUNTRY-CODE          PIC X(2).
           05  BINT-CANCELLED-FLAG        PIC X.
           05  BINT-CARGO-CLASS           PIC X(4).
           05  BINT-FILLER          PIC X(32).
