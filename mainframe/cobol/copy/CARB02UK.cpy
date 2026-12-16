      * ==================================================================
      * COPYBOOK : CARB02UK - IBERIA BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB02UK.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(12).
           05  CARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARB-UPDATED-TS            PIC X(26).
           05  CARB-VOYAGE-REF            PIC X(16).
           05  CARB-PORT-OF-DISCHARGE     PIC X(5).
           05  CARB-PORT-OF-LOADING       PIC X(5).
           05  CARB-EFFECTIVE-DATE        PIC 9(8).
           05  CARB-EFFECTIVE-DATE-R REDEFINES CARB-EFFECTIVE-DATE.
               10  CARB-YYYY  PIC 9(4).
               10  CARB-MM    PIC 99.
               10  CARB-DD    PIC 99.
           05  CARB-LINE-COUNT            PIC S9(9) COMP.
           05  CARB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARB-FILLER          PIC X(36).
