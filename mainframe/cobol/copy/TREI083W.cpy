      * ==================================================================
      * COPYBOOK : TREI083W - GULF1INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI083W.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(12).
           05  TREI-PORT-OF-DISCHARGE     PIC X(5).
           05  TREI-PORT-OF-LOADING       PIC X(5).
           05  TREI-CREATED-BY            PIC X(12).
           05  TREI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREI-PRIORITY              PIC S9(9) COMP.
           05  TREI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREI-LINE-COUNT            PIC S9(9) COMP.
           05  TREI-CANCELLED-FLAG        PIC X.
           05  TREI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREI-SETTLEMENT-DATE       PIC 9(8).
           05  TREI-SETTLEMENT-DATE-R REDEFINES TREI-SETTLEMENT-DATE.
               10  TREI-YYYY  PIC 9(4).
               10  TREI-MM    PIC 99.
               10  TREI-DD    PIC 99.
           05  TREI-FILLER          PIC X(36).
