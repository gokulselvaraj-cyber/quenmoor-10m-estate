      * ==================================================================
      * COPYBOOK : RECC03ZB - BALTIC CARGO RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC03ZB.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECONCILIATION-NO     PIC X(12).
           05  RECC-CARGO-REF             PIC X(12).
           05  RECC-COUNTRY-CODE          PIC X(2).
           05  RECC-VESSEL-NAME           PIC X(40).
           05  RECC-SETTLEMENT-DATE       PIC 9(8).
           05  RECC-SETTLEMENT-DATE-R REDEFINES RECC-SETTLEMENT-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECC-UPDATED-TS            PIC X(26).
           05  RECC-EFFECTIVE-DATE        PIC 9(8).
           05  RECC-EFFECTIVE-DATE-R REDEFINES RECC-EFFECTIVE-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-CREATED-BY            PIC X(12).
           05  RECC-CURRENCY-CODE         PIC X(3).
           05  RECC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECC-CONTACT-EMAIL         PIC X(80).
           05  RECC-CANCELLED-FLAG        PIC X.
           05  RECC-FILLER          PIC X(39).
