      * ==================================================================
      * COPYBOOK : SLIC03P5 - GULF CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC03P5.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(10).
           05  SLIC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIC-SETTLEMENT-DATE       PIC 9(8).
           05  SLIC-SETTLEMENT-DATE-R REDEFINES SLIC-SETTLEMENT-DATE.
               10  SLIC-YYYY  PIC 9(4).
               10  SLIC-MM    PIC 99.
               10  SLIC-DD    PIC 99.
           05  SLIC-CURRENCY-CODE         PIC X(3).
           05  SLIC-CARGO-CLASS           PIC X(4).
           05  SLIC-QUANTITY              PIC S9(9) COMP.
           05  SLIC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIC-CONTACT-EMAIL         PIC X(80).
           05  SLIC-CANCELLED-FLAG        PIC X.
           05  SLIC-CREATED-BY            PIC X(12).
           05  SLIC-FILLER          PIC X(33).
