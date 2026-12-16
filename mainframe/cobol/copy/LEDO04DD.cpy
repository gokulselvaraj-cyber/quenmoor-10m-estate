      * ==================================================================
      * COPYBOOK : LEDO04DD - BALTIC OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO04DD.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(10).
           05  LEDO-EFFECTIVE-DATE        PIC 9(8).
           05  LEDO-EFFECTIVE-DATE-R REDEFINES LEDO-EFFECTIVE-DATE.
               10  LEDO-YYYY  PIC 9(4).
               10  LEDO-MM    PIC 99.
               10  LEDO-DD    PIC 99.
           05  LEDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDO-CREATED-BY            PIC X(12).
           05  LEDO-EXPIRY-DATE           PIC 9(8).
           05  LEDO-EXPIRY-DATE-R REDEFINES LEDO-EXPIRY-DATE.
               10  LEDO-YYYY  PIC 9(4).
               10  LEDO-MM    PIC 99.
               10  LEDO-DD    PIC 99.
           05  LEDO-QUANTITY              PIC S9(9) COMP.
           05  LEDO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDO-INSURED-NAME          PIC X(60).
           05  LEDO-PERIL-CODE            PIC X(4).
           05  LEDO-CONTACT-EMAIL         PIC X(80).
           05  LEDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDO-FILLER          PIC X(17).
