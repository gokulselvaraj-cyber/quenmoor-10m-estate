      * ==================================================================
      * COPYBOOK : EXCT0083 - TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT0083.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(16).
           05  EXCT-INSURED-NAME          PIC X(60).
           05  EXCT-APPROVED-FLAG         PIC X.
           05  EXCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCT-COUNTRY-CODE          PIC X(2).
           05  EXCT-SURVEYOR-REF          PIC X(12).
           05  EXCT-LIEN-FLAG             PIC X.
           05  EXCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCT-EFFECTIVE-DATE        PIC 9(8).
           05  EXCT-EFFECTIVE-DATE-R REDEFINES EXCT-EFFECTIVE-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-UPDATED-TS            PIC X(26).
           05  EXCT-FILLER          PIC X(19).
