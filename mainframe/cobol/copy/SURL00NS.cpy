      * ==================================================================
      * COPYBOOK : SURL00NS - EMEA LIABILITY SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURL00NS.
           05  SURL-REC-TYPE        PIC X(2).
           05  SURL-SURVEYOR-NO           PIC X(12).
           05  SURL-LIABILITY-REF         PIC X(16).
           05  SURL-EFFECTIVE-DATE        PIC 9(8).
           05  SURL-EFFECTIVE-DATE-R REDEFINES SURL-EFFECTIVE-DATE.
               10  SURL-YYYY  PIC 9(4).
               10  SURL-MM    PIC 99.
               10  SURL-DD    PIC 99.
           05  SURL-LINE-COUNT            PIC S9(9) COMP.
           05  SURL-CREATED-BY            PIC X(12).
           05  SURL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURL-INSURED-NAME          PIC X(60).
           05  SURL-EXPIRY-DATE           PIC 9(8).
           05  SURL-EXPIRY-DATE-R REDEFINES SURL-EXPIRY-DATE.
               10  SURL-YYYY  PIC 9(4).
               10  SURL-MM    PIC 99.
               10  SURL-DD    PIC 99.
           05  SURL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURL-VESSEL-NAME           PIC X(40).
           05  SURL-SETTLEMENT-DATE       PIC 9(8).
           05  SURL-SETTLEMENT-DATE-R REDEFINES SURL-SETTLEMENT-DATE.
               10  SURL-YYYY  PIC 9(4).
               10  SURL-MM    PIC 99.
               10  SURL-DD    PIC 99.
           05  SURL-FILLER          PIC X(32).
