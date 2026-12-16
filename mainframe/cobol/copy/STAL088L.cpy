      * ==================================================================
      * COPYBOOK : STAL088L - GULF1LIABILITY STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAL088L.
           05  STAL-REC-TYPE        PIC X(2).
           05  STAL-STATEMENT-NO          PIC X(12).
           05  STAL-LIABILITY-REF         PIC X(16).
           05  STAL-SETTLEMENT-DATE       PIC 9(8).
           05  STAL-SETTLEMENT-DATE-R REDEFINES STAL-SETTLEMENT-DATE.
               10  STAL-YYYY  PIC 9(4).
               10  STAL-MM    PIC 99.
               10  STAL-DD    PIC 99.
           05  STAL-EFFECTIVE-DATE        PIC 9(8).
           05  STAL-EFFECTIVE-DATE-R REDEFINES STAL-EFFECTIVE-DATE.
               10  STAL-YYYY  PIC 9(4).
               10  STAL-MM    PIC 99.
               10  STAL-DD    PIC 99.
           05  STAL-INSURED-NAME          PIC X(60).
           05  STAL-PERIL-CODE            PIC X(4).
           05  STAL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAL-EXPIRY-DATE           PIC 9(8).
           05  STAL-EXPIRY-DATE-R REDEFINES STAL-EXPIRY-DATE.
               10  STAL-YYYY  PIC 9(4).
               10  STAL-MM    PIC 99.
               10  STAL-DD    PIC 99.
           05  STAL-CREATED-BY            PIC X(12).
           05  STAL-FILLER          PIC X(37).
