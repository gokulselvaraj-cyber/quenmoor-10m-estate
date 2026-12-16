      * ==================================================================
      * COPYBOOK : HOLI02ZN - IBERIA INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI02ZN.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(12).
           05  HOLI-COUNTRY-CODE          PIC X(2).
           05  HOLI-VESSEL-NAME           PIC X(40).
           05  HOLI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLI-CREATED-BY            PIC X(12).
           05  HOLI-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLI-SETTLEMENT-DATE       PIC 9(8).
           05  HOLI-SETTLEMENT-DATE-R REDEFINES HOLI-SETTLEMENT-DATE.
               10  HOLI-YYYY  PIC 9(4).
               10  HOLI-MM    PIC 99.
               10  HOLI-DD    PIC 99.
           05  HOLI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLI-LINE-COUNT            PIC S9(9) COMP.
           05  HOLI-CANCELLED-FLAG        PIC X.
           05  HOLI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLI-FILLER          PIC X(27).
