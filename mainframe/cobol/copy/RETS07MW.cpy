      * ==================================================================
      * COPYBOOK : RETS07MW - IBERIA1STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS07MW.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(10).
           05  RETS-COUNTRY-CODE          PIC X(2).
           05  RETS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETS-CREATED-TS            PIC X(26).
           05  RETS-SETTLEMENT-DATE       PIC 9(8).
           05  RETS-SETTLEMENT-DATE-R REDEFINES RETS-SETTLEMENT-DATE.
               10  RETS-YYYY  PIC 9(4).
               10  RETS-MM    PIC 99.
               10  RETS-DD    PIC 99.
           05  RETS-CONTACT-EMAIL         PIC X(80).
           05  RETS-CARGO-CLASS           PIC X(4).
           05  RETS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETS-LINE-COUNT            PIC S9(9) COMP.
           05  RETS-LIEN-FLAG             PIC X.
           05  RETS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETS-FILLER          PIC X(24).
