      * ==================================================================
      * COPYBOOK : QUOB01FQ - APAC BROKER QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOB01FQ.
           05  QUOB-REC-TYPE        PIC X(2).
           05  QUOB-QUOTE-NO              PIC X(12).
           05  QUOB-BROKER-REF            PIC X(10).
           05  QUOB-EFFECTIVE-DATE        PIC 9(8).
           05  QUOB-EFFECTIVE-DATE-R REDEFINES QUOB-EFFECTIVE-DATE.
               10  QUOB-YYYY  PIC 9(4).
               10  QUOB-MM    PIC 99.
               10  QUOB-DD    PIC 99.
           05  QUOB-PORT-OF-LOADING       PIC X(5).
           05  QUOB-TREATY-REF            PIC X(12).
           05  QUOB-QUANTITY              PIC S9(9) COMP.
           05  QUOB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOB-UPDATED-TS            PIC X(26).
           05  QUOB-EXPIRY-DATE           PIC 9(8).
           05  QUOB-EXPIRY-DATE-R REDEFINES QUOB-EXPIRY-DATE.
               10  QUOB-YYYY  PIC 9(4).
               10  QUOB-MM    PIC 99.
               10  QUOB-DD    PIC 99.
           05  QUOB-FILLER          PIC X(30).
