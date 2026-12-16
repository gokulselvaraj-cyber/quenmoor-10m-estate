      * ==================================================================
      * COPYBOOK : RATB05T4 - APAC1BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB05T4.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(16).
           05  RATB-EFFECTIVE-DATE        PIC 9(8).
           05  RATB-EFFECTIVE-DATE-R REDEFINES RATB-EFFECTIVE-DATE.
               10  RATB-YYYY  PIC 9(4).
               10  RATB-MM    PIC 99.
               10  RATB-DD    PIC 99.
           05  RATB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATB-CREATED-BY            PIC X(12).
           05  RATB-SETTLEMENT-DATE       PIC 9(8).
           05  RATB-SETTLEMENT-DATE-R REDEFINES RATB-SETTLEMENT-DATE.
               10  RATB-YYYY  PIC 9(4).
               10  RATB-MM    PIC 99.
               10  RATB-DD    PIC 99.
           05  RATB-CANCELLED-FLAG        PIC X.
           05  RATB-LIEN-FLAG             PIC X.
           05  RATB-APPROVED-FLAG         PIC X.
           05  RATB-LINE-COUNT            PIC S9(9) COMP.
           05  RATB-CURRENCY-CODE         PIC X(3).
           05  RATB-FILLER          PIC X(32).
