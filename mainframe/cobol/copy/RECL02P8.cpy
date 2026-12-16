      * ==================================================================
      * COPYBOOK : RECL02P8 - NORDIC LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL02P8.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(16).
           05  RECL-COUNTRY-CODE          PIC X(2).
           05  RECL-QUANTITY              PIC S9(9) COMP.
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECL-INSURED-NAME          PIC X(60).
           05  RECL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECL-REMARKS               PIC X(120).
           05  RECL-SETTLEMENT-DATE       PIC 9(8).
           05  RECL-SETTLEMENT-DATE-R REDEFINES RECL-SETTLEMENT-DATE.
               10  RECL-YYYY  PIC 9(4).
               10  RECL-MM    PIC 99.
               10  RECL-DD    PIC 99.
           05  RECL-FILLER          PIC X(36).
