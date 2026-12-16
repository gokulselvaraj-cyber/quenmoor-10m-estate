      * ==================================================================
      * COPYBOOK : RECF003W - FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF003W.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-LINE-COUNT            PIC S9(9) COMP.
           05  RECF-CREATED-TS            PIC X(26).
           05  RECF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECF-BROKER-REF            PIC X(14).
           05  RECF-CREATED-BY            PIC X(12).
           05  RECF-SETTLEMENT-DATE       PIC 9(8).
           05  RECF-SETTLEMENT-DATE-R REDEFINES RECF-SETTLEMENT-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-INSURED-NAME          PIC X(60).
           05  RECF-QUANTITY              PIC S9(9) COMP.
           05  RECF-CURRENCY-CODE         PIC X(3).
           05  RECF-COUNTRY-CODE          PIC X(2).
           05  RECF-FILLER          PIC X(36).
