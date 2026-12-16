      * ==================================================================
      * COPYBOOK : RATP03YG - BALTIC PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP03YG.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(12).
           05  RATP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATP-CONTACT-EMAIL         PIC X(80).
           05  RATP-PORT-OF-DISCHARGE     PIC X(5).
           05  RATP-CARGO-CLASS           PIC X(4).
           05  RATP-LINE-COUNT            PIC S9(9) COMP.
           05  RATP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATP-EFFECTIVE-DATE        PIC 9(8).
           05  RATP-EFFECTIVE-DATE-R REDEFINES RATP-EFFECTIVE-DATE.
               10  RATP-YYYY  PIC 9(4).
               10  RATP-MM    PIC 99.
               10  RATP-DD    PIC 99.
           05  RATP-SETTLEMENT-DATE       PIC 9(8).
           05  RATP-SETTLEMENT-DATE-R REDEFINES RATP-SETTLEMENT-DATE.
               10  RATP-YYYY  PIC 9(4).
               10  RATP-MM    PIC 99.
               10  RATP-DD    PIC 99.
           05  RATP-FILLER          PIC X(32).
