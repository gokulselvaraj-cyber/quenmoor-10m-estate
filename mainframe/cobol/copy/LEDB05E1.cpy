      * ==================================================================
      * COPYBOOK : LEDB05E1 - EMEA1BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB05E1.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(10).
           05  LEDB-LINE-COUNT            PIC S9(9) COMP.
           05  LEDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDB-CARGO-CLASS           PIC X(4).
           05  LEDB-INSURED-NAME          PIC X(60).
           05  LEDB-UPDATED-TS            PIC X(26).
           05  LEDB-LIEN-FLAG             PIC X.
           05  LEDB-EFFECTIVE-DATE        PIC 9(8).
           05  LEDB-EFFECTIVE-DATE-R REDEFINES LEDB-EFFECTIVE-DATE.
               10  LEDB-YYYY  PIC 9(4).
               10  LEDB-MM    PIC 99.
               10  LEDB-DD    PIC 99.
           05  LEDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDB-REMARKS               PIC X(120).
           05  LEDB-CONTACT-EMAIL         PIC X(80).
           05  LEDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDB-FILLER          PIC X(17).
