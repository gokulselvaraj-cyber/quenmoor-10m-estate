      * ==================================================================
      * COPYBOOK : QUOB00BQ - BROKER QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOB00BQ.
           05  QUOB-REC-TYPE        PIC X(2).
           05  QUOB-QUOTE-NO              PIC X(12).
           05  QUOB-BROKER-REF            PIC X(12).
           05  QUOB-EFFECTIVE-DATE        PIC 9(8).
           05  QUOB-EFFECTIVE-DATE-R REDEFINES QUOB-EFFECTIVE-DATE.
               10  QUOB-YYYY  PIC 9(4).
               10  QUOB-MM    PIC 99.
               10  QUOB-DD    PIC 99.
           05  QUOB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOB-TREATY-REF            PIC X(12).
           05  QUOB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOB-PRIORITY              PIC S9(9) COMP.
           05  QUOB-PERIL-CODE            PIC X(4).
           05  QUOB-APPROVED-FLAG         PIC X.
           05  QUOB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOB-FILLER          PIC X(30).
