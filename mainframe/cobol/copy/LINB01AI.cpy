      * ==================================================================
      * COPYBOOK : LINB01AI - APAC BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB01AI.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(10).
           05  LINB-CANCELLED-FLAG        PIC X.
           05  LINB-INSURED-NAME          PIC X(60).
           05  LINB-APPROVED-FLAG         PIC X.
           05  LINB-EFFECTIVE-DATE        PIC 9(8).
           05  LINB-EFFECTIVE-DATE-R REDEFINES LINB-EFFECTIVE-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-REMARKS               PIC X(120).
           05  LINB-LINE-COUNT            PIC S9(9) COMP.
           05  LINB-VOYAGE-REF            PIC X(16).
           05  LINB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINB-PORT-OF-DISCHARGE     PIC X(5).
           05  LINB-FILLER          PIC X(34).
