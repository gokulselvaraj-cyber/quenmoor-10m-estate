      * ==================================================================
      * COPYBOOK : COMC00UI - EMEA CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC00UI.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(10).
           05  COMC-PORT-OF-LOADING       PIC X(5).
           05  COMC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMC-LINE-COUNT            PIC S9(9) COMP.
           05  COMC-SETTLEMENT-DATE       PIC 9(8).
           05  COMC-SETTLEMENT-DATE-R REDEFINES COMC-SETTLEMENT-DATE.
               10  COMC-YYYY  PIC 9(4).
               10  COMC-MM    PIC 99.
               10  COMC-DD    PIC 99.
           05  COMC-BROKER-REF            PIC X(14).
           05  COMC-VOYAGE-REF            PIC X(16).
           05  COMC-FILLER          PIC X(34).
