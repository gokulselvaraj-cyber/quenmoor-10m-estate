      * ==================================================================
      * COPYBOOK : QUOB01ZQ - AMER BROKER QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOB01ZQ.
           05  QUOB-REC-TYPE        PIC X(2).
           05  QUOB-QUOTE-NO              PIC X(12).
           05  QUOB-BROKER-REF            PIC X(16).
           05  QUOB-INSURED-NAME          PIC X(60).
           05  QUOB-REMARKS               PIC X(120).
           05  QUOB-EFFECTIVE-DATE        PIC 9(8).
           05  QUOB-EFFECTIVE-DATE-R REDEFINES QUOB-EFFECTIVE-DATE.
               10  QUOB-YYYY  PIC 9(4).
               10  QUOB-MM    PIC 99.
               10  QUOB-DD    PIC 99.
           05  QUOB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOB-SETTLEMENT-DATE       PIC 9(8).
           05  QUOB-SETTLEMENT-DATE-R REDEFINES QUOB-SETTLEMENT-DATE.
               10  QUOB-YYYY  PIC 9(4).
               10  QUOB-MM    PIC 99.
               10  QUOB-DD    PIC 99.
           05  QUOB-APPROVED-FLAG         PIC X.
           05  QUOB-LINE-COUNT            PIC S9(9) COMP.
           05  QUOB-PORT-OF-LOADING       PIC X(5).
           05  QUOB-PERIL-CODE            PIC X(4).
           05  QUOB-FILLER          PIC X(30).
