      * ==================================================================
      * COPYBOOK : RATO070G - NORDIC1OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO070G.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(12).
           05  RATO-VOYAGE-REF            PIC X(16).
           05  RATO-PRIORITY              PIC S9(9) COMP.
           05  RATO-CREATED-TS            PIC X(26).
           05  RATO-SETTLEMENT-DATE       PIC 9(8).
           05  RATO-SETTLEMENT-DATE-R REDEFINES RATO-SETTLEMENT-DATE.
               10  RATO-YYYY  PIC 9(4).
               10  RATO-MM    PIC 99.
               10  RATO-DD    PIC 99.
           05  RATO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATO-SURVEYOR-REF          PIC X(12).
           05  RATO-PERIL-CODE            PIC X(4).
           05  RATO-CANCELLED-FLAG        PIC X.
           05  RATO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATO-FILLER          PIC X(32).
