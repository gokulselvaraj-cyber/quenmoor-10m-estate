      * ==================================================================
      * COPYBOOK : CONC004A - CARGO CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC004A.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONTAINER-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(10).
           05  CONC-LINE-COUNT            PIC S9(9) COMP.
           05  CONC-CREATED-TS            PIC X(26).
           05  CONC-LIEN-FLAG             PIC X.
           05  CONC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONC-CONTACT-EMAIL         PIC X(80).
           05  CONC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONC-SETTLEMENT-DATE       PIC 9(8).
           05  CONC-SETTLEMENT-DATE-R REDEFINES CONC-SETTLEMENT-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-FILLER          PIC X(26).
