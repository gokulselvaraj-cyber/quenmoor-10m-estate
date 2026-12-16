      * ==================================================================
      * COPYBOOK : STAL07OL - IBERIA1LIABILITY STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAL07OL.
           05  STAL-REC-TYPE        PIC X(2).
           05  STAL-STATEMENT-NO          PIC X(12).
           05  STAL-LIABILITY-REF         PIC X(12).
           05  STAL-CREATED-TS            PIC X(26).
           05  STAL-VESSEL-NAME           PIC X(40).
           05  STAL-CREATED-BY            PIC X(12).
           05  STAL-CARGO-CLASS           PIC X(4).
           05  STAL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAL-EFFECTIVE-DATE        PIC 9(8).
           05  STAL-EFFECTIVE-DATE-R REDEFINES STAL-EFFECTIVE-DATE.
               10  STAL-YYYY  PIC 9(4).
               10  STAL-MM    PIC 99.
               10  STAL-DD    PIC 99.
           05  STAL-QUANTITY              PIC S9(9) COMP.
           05  STAL-INSURED-NAME          PIC X(60).
           05  STAL-UPDATED-TS            PIC X(26).
           05  STAL-PRIORITY              PIC S9(9) COMP.
           05  STAL-FILLER          PIC X(37).
