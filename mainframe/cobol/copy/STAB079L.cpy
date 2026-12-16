      * ==================================================================
      * COPYBOOK : STAB079L - IBERIA1BROKER STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAB079L.
           05  STAB-REC-TYPE        PIC X(2).
           05  STAB-STATEMENT-NO          PIC X(12).
           05  STAB-BROKER-REF            PIC X(10).
           05  STAB-EXPIRY-DATE           PIC 9(8).
           05  STAB-EXPIRY-DATE-R REDEFINES STAB-EXPIRY-DATE.
               10  STAB-YYYY  PIC 9(4).
               10  STAB-MM    PIC 99.
               10  STAB-DD    PIC 99.
           05  STAB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAB-LINE-COUNT            PIC S9(9) COMP.
           05  STAB-PERIL-CODE            PIC X(4).
           05  STAB-QUANTITY              PIC S9(9) COMP.
           05  STAB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAB-COUNTRY-CODE          PIC X(2).
           05  STAB-EFFECTIVE-DATE        PIC 9(8).
           05  STAB-EFFECTIVE-DATE-R REDEFINES STAB-EFFECTIVE-DATE.
               10  STAB-YYYY  PIC 9(4).
               10  STAB-MM    PIC 99.
               10  STAB-DD    PIC 99.
           05  STAB-CARGO-CLASS           PIC X(4).
           05  STAB-FILLER          PIC X(25).
