      * ==================================================================
      * COPYBOOK : QUOL042Q - BALTIC LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL042Q.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(16).
           05  QUOL-SURVEYOR-REF          PIC X(12).
           05  QUOL-QUANTITY              PIC S9(9) COMP.
           05  QUOL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOL-REMARKS               PIC X(120).
           05  QUOL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOL-SETTLEMENT-DATE       PIC 9(8).
           05  QUOL-SETTLEMENT-DATE-R REDEFINES QUOL-SETTLEMENT-DATE.
               10  QUOL-YYYY  PIC 9(4).
               10  QUOL-MM    PIC 99.
               10  QUOL-DD    PIC 99.
           05  QUOL-UPDATED-TS            PIC X(26).
           05  QUOL-CANCELLED-FLAG        PIC X.
           05  QUOL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOL-FILLER          PIC X(18).
