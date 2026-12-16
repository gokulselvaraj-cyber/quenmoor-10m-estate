      * ==================================================================
      * COPYBOOK : TREB05LW - APAC1BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB05LW.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(10).
           05  TREB-APPROVED-FLAG         PIC X.
           05  TREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREB-LINE-COUNT            PIC S9(9) COMP.
           05  TREB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREB-EFFECTIVE-DATE        PIC 9(8).
           05  TREB-EFFECTIVE-DATE-R REDEFINES TREB-EFFECTIVE-DATE.
               10  TREB-YYYY  PIC 9(4).
               10  TREB-MM    PIC 99.
               10  TREB-DD    PIC 99.
           05  TREB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREB-CURRENCY-CODE         PIC X(3).
           05  TREB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREB-PORT-OF-DISCHARGE     PIC X(5).
           05  TREB-FILLER          PIC X(36).
