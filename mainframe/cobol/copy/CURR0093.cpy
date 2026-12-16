      * ==================================================================
      * COPYBOOK : CURR0093 - REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR0093.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(10).
           05  CURR-TREATY-REF            PIC X(12).
           05  CURR-UPDATED-TS            PIC X(26).
           05  CURR-SETTLEMENT-DATE       PIC 9(8).
           05  CURR-SETTLEMENT-DATE-R REDEFINES CURR-SETTLEMENT-DATE.
               10  CURR-YYYY  PIC 9(4).
               10  CURR-MM    PIC 99.
               10  CURR-DD    PIC 99.
           05  CURR-PRIORITY              PIC S9(9) COMP.
           05  CURR-INSURED-NAME          PIC X(60).
           05  CURR-VOYAGE-REF            PIC X(16).
           05  CURR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURR-LINE-COUNT            PIC S9(9) COMP.
           05  CURR-CURRENCY-CODE         PIC X(3).
           05  CURR-FILLER          PIC X(31).
