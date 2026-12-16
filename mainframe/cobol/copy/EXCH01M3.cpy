      * ==================================================================
      * COPYBOOK : EXCH01M3 - APAC HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH01M3.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(10).
           05  EXCH-CONTACT-EMAIL         PIC X(80).
           05  EXCH-CREATED-TS            PIC X(26).
           05  EXCH-TREATY-REF            PIC X(12).
           05  EXCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCH-LINE-COUNT            PIC S9(9) COMP.
           05  EXCH-SURVEYOR-REF          PIC X(12).
           05  EXCH-INSURED-NAME          PIC X(60).
           05  EXCH-CARGO-CLASS           PIC X(4).
           05  EXCH-EXPIRY-DATE           PIC 9(8).
           05  EXCH-EXPIRY-DATE-R REDEFINES EXCH-EXPIRY-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(19).
