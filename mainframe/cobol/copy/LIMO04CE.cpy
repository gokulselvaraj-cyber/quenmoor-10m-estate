      * ==================================================================
      * COPYBOOK : LIMO04CE - BALTIC OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO04CE.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(12).
           05  LIMO-CURRENCY-CODE         PIC X(3).
           05  LIMO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMO-CANCELLED-FLAG        PIC X.
           05  LIMO-VOYAGE-REF            PIC X(16).
           05  LIMO-SETTLEMENT-DATE       PIC 9(8).
           05  LIMO-SETTLEMENT-DATE-R REDEFINES LIMO-SETTLEMENT-DATE.
               10  LIMO-YYYY  PIC 9(4).
               10  LIMO-MM    PIC 99.
               10  LIMO-DD    PIC 99.
           05  LIMO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMO-CREATED-BY            PIC X(12).
           05  LIMO-PRIORITY              PIC S9(9) COMP.
           05  LIMO-QUANTITY              PIC S9(9) COMP.
           05  LIMO-VESSEL-NAME           PIC X(40).
           05  LIMO-UPDATED-TS            PIC X(26).
           05  LIMO-INSURED-NAME          PIC X(60).
           05  LIMO-FILLER          PIC X(30).
