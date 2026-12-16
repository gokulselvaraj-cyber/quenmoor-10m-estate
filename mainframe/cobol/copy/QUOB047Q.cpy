      * ==================================================================
      * COPYBOOK : QUOB047Q - BALTIC BROKER QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOB047Q.
           05  QUOB-REC-TYPE        PIC X(2).
           05  QUOB-QUOTE-NO              PIC X(12).
           05  QUOB-BROKER-REF            PIC X(12).
           05  QUOB-CURRENCY-CODE         PIC X(3).
           05  QUOB-SETTLEMENT-DATE       PIC 9(8).
           05  QUOB-SETTLEMENT-DATE-R REDEFINES QUOB-SETTLEMENT-DATE.
               10  QUOB-YYYY  PIC 9(4).
               10  QUOB-MM    PIC 99.
               10  QUOB-DD    PIC 99.
           05  QUOB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOB-EFFECTIVE-DATE        PIC 9(8).
           05  QUOB-EFFECTIVE-DATE-R REDEFINES QUOB-EFFECTIVE-DATE.
               10  QUOB-YYYY  PIC 9(4).
               10  QUOB-MM    PIC 99.
               10  QUOB-DD    PIC 99.
           05  QUOB-UPDATED-TS            PIC X(26).
           05  QUOB-QUANTITY              PIC S9(9) COMP.
           05  QUOB-VESSEL-NAME           PIC X(40).
           05  QUOB-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOB-FILLER          PIC X(30).
