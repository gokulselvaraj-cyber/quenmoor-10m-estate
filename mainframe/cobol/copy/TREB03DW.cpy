      * ==================================================================
      * COPYBOOK : TREB03DW - GULF BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB03DW.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(16).
           05  TREB-EFFECTIVE-DATE        PIC 9(8).
           05  TREB-EFFECTIVE-DATE-R REDEFINES TREB-EFFECTIVE-DATE.
               10  TREB-YYYY  PIC 9(4).
               10  TREB-MM    PIC 99.
               10  TREB-DD    PIC 99.
           05  TREB-TREATY-REF            PIC X(12).
           05  TREB-PORT-OF-DISCHARGE     PIC X(5).
           05  TREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREB-REMARKS               PIC X(120).
           05  TREB-CURRENCY-CODE         PIC X(3).
           05  TREB-LINE-COUNT            PIC S9(9) COMP.
           05  TREB-FILLER          PIC X(36).
