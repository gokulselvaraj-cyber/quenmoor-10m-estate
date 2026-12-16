      * ==================================================================
      * COPYBOOK : CURB01YR - AMER BROKER CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURB01YR.
           05  CURB-REC-TYPE        PIC X(2).
           05  CURB-CURRENCY-NO           PIC X(12).
           05  CURB-BROKER-REF            PIC X(10).
           05  CURB-PERIL-CODE            PIC X(4).
           05  CURB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURB-PRIORITY              PIC S9(9) COMP.
           05  CURB-REMARKS               PIC X(120).
           05  CURB-QUANTITY              PIC S9(9) COMP.
           05  CURB-SETTLEMENT-DATE       PIC 9(8).
           05  CURB-SETTLEMENT-DATE-R REDEFINES CURB-SETTLEMENT-DATE.
               10  CURB-YYYY  PIC 9(4).
               10  CURB-MM    PIC 99.
               10  CURB-DD    PIC 99.
           05  CURB-EFFECTIVE-DATE        PIC 9(8).
           05  CURB-EFFECTIVE-DATE-R REDEFINES CURB-EFFECTIVE-DATE.
               10  CURB-YYYY  PIC 9(4).
               10  CURB-MM    PIC 99.
               10  CURB-DD    PIC 99.
           05  CURB-PORT-OF-DISCHARGE     PIC X(5).
           05  CURB-INSURED-NAME          PIC X(60).
           05  CURB-LINE-COUNT            PIC S9(9) COMP.
           05  CURB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURB-APPROVED-FLAG         PIC X.
           05  CURB-FILLER          PIC X(19).
