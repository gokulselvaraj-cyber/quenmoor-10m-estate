      * ==================================================================
      * COPYBOOK : CURR05T3 - APAC1REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR05T3.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(10).
           05  CURR-TREATY-REF            PIC X(12).
           05  CURR-CURRENCY-CODE         PIC X(3).
           05  CURR-SETTLEMENT-DATE       PIC 9(8).
           05  CURR-SETTLEMENT-DATE-R REDEFINES CURR-SETTLEMENT-DATE.
               10  CURR-YYYY  PIC 9(4).
               10  CURR-MM    PIC 99.
               10  CURR-DD    PIC 99.
           05  CURR-QUANTITY              PIC S9(9) COMP.
           05  CURR-BROKER-REF            PIC X(14).
           05  CURR-LIEN-FLAG             PIC X.
           05  CURR-PRIORITY              PIC S9(9) COMP.
           05  CURR-FILLER          PIC X(31).
