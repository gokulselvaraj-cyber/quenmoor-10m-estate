      * ==================================================================
      * COPYBOOK : HOLI057N - EMEA1INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI057N.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(16).
           05  HOLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLI-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLI-CANCELLED-FLAG        PIC X.
           05  HOLI-TREATY-REF            PIC X(12).
           05  HOLI-SETTLEMENT-DATE       PIC 9(8).
           05  HOLI-SETTLEMENT-DATE-R REDEFINES HOLI-SETTLEMENT-DATE.
               10  HOLI-YYYY  PIC 9(4).
               10  HOLI-MM    PIC 99.
               10  HOLI-DD    PIC 99.
           05  HOLI-PORT-OF-LOADING       PIC X(5).
           05  HOLI-CREATED-TS            PIC X(26).
           05  HOLI-CURRENCY-CODE         PIC X(3).
           05  HOLI-BROKER-REF            PIC X(14).
           05  HOLI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLI-LIEN-FLAG             PIC X.
           05  HOLI-FILLER          PIC X(27).
