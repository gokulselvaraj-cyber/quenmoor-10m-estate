      * ==================================================================
      * COPYBOOK : LINT04J6 - LEVANT TRANSIT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINT04J6.
           05  LINT-REC-TYPE        PIC X(2).
           05  LINT-LINESLIP-NO           PIC X(12).
           05  LINT-TRANSIT-REF           PIC X(16).
           05  LINT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINT-CANCELLED-FLAG        PIC X.
           05  LINT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINT-SETTLEMENT-DATE       PIC 9(8).
           05  LINT-SETTLEMENT-DATE-R REDEFINES LINT-SETTLEMENT-DATE.
               10  LINT-YYYY  PIC 9(4).
               10  LINT-MM    PIC 99.
               10  LINT-DD    PIC 99.
           05  LINT-LIEN-FLAG             PIC X.
           05  LINT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINT-FILLER          PIC X(34).
