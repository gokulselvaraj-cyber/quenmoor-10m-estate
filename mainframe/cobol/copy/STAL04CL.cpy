      * ==================================================================
      * COPYBOOK : STAL04CL - BALTIC LIABILITY STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAL04CL.
           05  STAL-REC-TYPE        PIC X(2).
           05  STAL-STATEMENT-NO          PIC X(12).
           05  STAL-LIABILITY-REF         PIC X(12).
           05  STAL-CREATED-TS            PIC X(26).
           05  STAL-EXPIRY-DATE           PIC 9(8).
           05  STAL-EXPIRY-DATE-R REDEFINES STAL-EXPIRY-DATE.
               10  STAL-YYYY  PIC 9(4).
               10  STAL-MM    PIC 99.
               10  STAL-DD    PIC 99.
           05  STAL-SURVEYOR-REF          PIC X(12).
           05  STAL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAL-LIEN-FLAG             PIC X.
           05  STAL-VOYAGE-REF            PIC X(16).
           05  STAL-LINE-COUNT            PIC S9(9) COMP.
           05  STAL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAL-FILLER          PIC X(37).
