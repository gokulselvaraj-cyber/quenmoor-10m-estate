      * ==================================================================
      * COPYBOOK : CONL01ZC - AMER LIABILITY CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL01ZC.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONDITION-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(16).
           05  CONL-UPDATED-TS            PIC X(26).
           05  CONL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONL-REMARKS               PIC X(120).
           05  CONL-VOYAGE-REF            PIC X(16).
           05  CONL-SETTLEMENT-DATE       PIC 9(8).
           05  CONL-SETTLEMENT-DATE-R REDEFINES CONL-SETTLEMENT-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-INSURED-NAME          PIC X(60).
           05  CONL-BROKER-REF            PIC X(14).
           05  CONL-EFFECTIVE-DATE        PIC 9(8).
           05  CONL-EFFECTIVE-DATE-R REDEFINES CONL-EFFECTIVE-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-FILLER          PIC X(16).
