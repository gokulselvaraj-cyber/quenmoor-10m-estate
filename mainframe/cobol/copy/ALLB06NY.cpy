      * ==================================================================
      * COPYBOOK : ALLB06NY - AMER1BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB06NY.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(12).
           05  ALLB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLB-CANCELLED-FLAG        PIC X.
           05  ALLB-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLB-CURRENCY-CODE         PIC X(3).
           05  ALLB-LINE-COUNT            PIC S9(9) COMP.
           05  ALLB-SETTLEMENT-DATE       PIC 9(8).
           05  ALLB-SETTLEMENT-DATE-R REDEFINES ALLB-SETTLEMENT-DATE.
               10  ALLB-YYYY  PIC 9(4).
               10  ALLB-MM    PIC 99.
               10  ALLB-DD    PIC 99.
           05  ALLB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLB-FILLER          PIC X(38).
