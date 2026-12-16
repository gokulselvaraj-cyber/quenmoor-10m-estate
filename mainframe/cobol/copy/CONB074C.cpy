      * ==================================================================
      * COPYBOOK : CONB074C - NORDIC1BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB074C.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(12).
           05  CONB-CARGO-CLASS           PIC X(4).
           05  CONB-QUANTITY              PIC S9(9) COMP.
           05  CONB-CREATED-TS            PIC X(26).
           05  CONB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONB-CONTACT-EMAIL         PIC X(80).
           05  CONB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONB-INSURED-NAME          PIC X(60).
           05  CONB-EFFECTIVE-DATE        PIC 9(8).
           05  CONB-EFFECTIVE-DATE-R REDEFINES CONB-EFFECTIVE-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-CREATED-BY            PIC X(12).
           05  CONB-FILLER          PIC X(28).
