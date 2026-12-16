      * ==================================================================
      * COPYBOOK : TREL06KW - AMER1LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL06KW.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(10).
           05  TREL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREL-VOYAGE-REF            PIC X(16).
           05  TREL-PORT-OF-LOADING       PIC X(5).
           05  TREL-SETTLEMENT-DATE       PIC 9(8).
           05  TREL-SETTLEMENT-DATE-R REDEFINES TREL-SETTLEMENT-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-CURRENCY-CODE         PIC X(3).
           05  TREL-UPDATED-TS            PIC X(26).
           05  TREL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREL-STATUS-CODE           PIC X(3).
           05  TREL-FILLER          PIC X(24).
