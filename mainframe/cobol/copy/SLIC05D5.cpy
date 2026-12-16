      * ==================================================================
      * COPYBOOK : SLIC05D5 - EMEA1CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC05D5.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(16).
           05  SLIC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIC-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIC-SETTLEMENT-DATE       PIC 9(8).
           05  SLIC-SETTLEMENT-DATE-R REDEFINES SLIC-SETTLEMENT-DATE.
               10  SLIC-YYYY  PIC 9(4).
               10  SLIC-MM    PIC 99.
               10  SLIC-DD    PIC 99.
           05  SLIC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIC-CANCELLED-FLAG        PIC X.
           05  SLIC-VESSEL-NAME           PIC X(40).
           05  SLIC-FILLER          PIC X(33).
