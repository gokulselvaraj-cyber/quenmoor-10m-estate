      * ==================================================================
      * COPYBOOK : CARM00AW - MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM00AW.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(10).
           05  CARM-CURRENCY-CODE         PIC X(3).
           05  CARM-PRIORITY              PIC S9(9) COMP.
           05  CARM-LINE-COUNT            PIC S9(9) COMP.
           05  CARM-PORT-OF-DISCHARGE     PIC X(5).
           05  CARM-COUNTRY-CODE          PIC X(2).
           05  CARM-PORT-OF-LOADING       PIC X(5).
           05  CARM-UPDATED-TS            PIC X(26).
           05  CARM-INSURED-NAME          PIC X(60).
           05  CARM-SETTLEMENT-DATE       PIC 9(8).
           05  CARM-SETTLEMENT-DATE-R REDEFINES CARM-SETTLEMENT-DATE.
               10  CARM-YYYY  PIC 9(4).
               10  CARM-MM    PIC 99.
               10  CARM-DD    PIC 99.
           05  CARM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARM-BROKER-REF            PIC X(14).
           05  CARM-CANCELLED-FLAG        PIC X.
           05  CARM-FILLER          PIC X(24).
