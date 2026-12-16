      * ==================================================================
      * COPYBOOK : SALB000L - BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB000L.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(10).
           05  SALB-PERIL-CODE            PIC X(4).
           05  SALB-EFFECTIVE-DATE        PIC 9(8).
           05  SALB-EFFECTIVE-DATE-R REDEFINES SALB-EFFECTIVE-DATE.
               10  SALB-YYYY  PIC 9(4).
               10  SALB-MM    PIC 99.
               10  SALB-DD    PIC 99.
           05  SALB-LINE-COUNT            PIC S9(9) COMP.
           05  SALB-COUNTRY-CODE          PIC X(2).
           05  SALB-PORT-OF-DISCHARGE     PIC X(5).
           05  SALB-TREATY-REF            PIC X(12).
           05  SALB-CANCELLED-FLAG        PIC X.
           05  SALB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALB-PRIORITY              PIC S9(9) COMP.
           05  SALB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALB-FILLER          PIC X(37).
