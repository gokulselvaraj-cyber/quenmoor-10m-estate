      * ==================================================================
      * COPYBOOK : BINO00D4 - OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO00D4.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(12).
           05  BINO-LINE-COUNT            PIC S9(9) COMP.
           05  BINO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINO-INSURED-NAME          PIC X(60).
           05  BINO-PORT-OF-DISCHARGE     PIC X(5).
           05  BINO-CREATED-BY            PIC X(12).
           05  BINO-PRIORITY              PIC S9(9) COMP.
           05  BINO-APPROVED-FLAG         PIC X.
           05  BINO-PERIL-CODE            PIC X(4).
           05  BINO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINO-CURRENCY-CODE         PIC X(3).
           05  BINO-PORT-OF-LOADING       PIC X(5).
           05  BINO-FILLER          PIC X(32).
