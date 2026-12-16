      * ==================================================================
      * COPYBOOK : LEDB05Y1 - APAC1BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB05Y1.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(16).
           05  LEDB-CREATED-BY            PIC X(12).
           05  LEDB-CONTACT-EMAIL         PIC X(80).
           05  LEDB-CREATED-TS            PIC X(26).
           05  LEDB-SETTLEMENT-DATE       PIC 9(8).
           05  LEDB-SETTLEMENT-DATE-R REDEFINES LEDB-SETTLEMENT-DATE.
               10  LEDB-YYYY  PIC 9(4).
               10  LEDB-MM    PIC 99.
               10  LEDB-DD    PIC 99.
           05  LEDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDB-UPDATED-TS            PIC X(26).
           05  LEDB-FILLER          PIC X(17).
