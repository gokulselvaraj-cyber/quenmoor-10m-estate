      * ==================================================================
      * COPYBOOK : RESH046J - BALTIC HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH046J.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(16).
           05  RESH-INSURED-NAME          PIC X(60).
           05  RESH-PRIORITY              PIC S9(9) COMP.
           05  RESH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESH-SETTLEMENT-DATE       PIC 9(8).
           05  RESH-SETTLEMENT-DATE-R REDEFINES RESH-SETTLEMENT-DATE.
               10  RESH-YYYY  PIC 9(4).
               10  RESH-MM    PIC 99.
               10  RESH-DD    PIC 99.
           05  RESH-CURRENCY-CODE         PIC X(3).
           05  RESH-PORT-OF-DISCHARGE     PIC X(5).
           05  RESH-SURVEYOR-REF          PIC X(12).
           05  RESH-FILLER          PIC X(35).
