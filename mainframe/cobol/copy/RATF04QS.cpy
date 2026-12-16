      * ==================================================================
      * COPYBOOK : RATF04QS - LEVANT FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF04QS.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(12).
           05  RATF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATF-CREATED-BY            PIC X(12).
           05  RATF-CREATED-TS            PIC X(26).
           05  RATF-SURVEYOR-REF          PIC X(12).
           05  RATF-EFFECTIVE-DATE        PIC 9(8).
           05  RATF-EFFECTIVE-DATE-R REDEFINES RATF-EFFECTIVE-DATE.
               10  RATF-YYYY  PIC 9(4).
               10  RATF-MM    PIC 99.
               10  RATF-DD    PIC 99.
           05  RATF-INSURED-NAME          PIC X(60).
           05  RATF-CURRENCY-CODE         PIC X(3).
           05  RATF-FILLER          PIC X(20).
