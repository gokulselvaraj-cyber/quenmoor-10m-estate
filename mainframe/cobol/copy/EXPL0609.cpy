      * ==================================================================
      * COPYBOOK : EXPL0609 - APAC1LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL0609.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(12).
           05  EXPL-CREATED-TS            PIC X(26).
           05  EXPL-PRIORITY              PIC S9(9) COMP.
           05  EXPL-CURRENCY-CODE         PIC X(3).
           05  EXPL-PERIL-CODE            PIC X(4).
           05  EXPL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPL-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPL-EFFECTIVE-DATE        PIC 9(8).
           05  EXPL-EFFECTIVE-DATE-R REDEFINES EXPL-EFFECTIVE-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-UPDATED-TS            PIC X(26).
           05  EXPL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPL-APPROVED-FLAG         PIC X.
           05  EXPL-SURVEYOR-REF          PIC X(12).
           05  EXPL-FILLER          PIC X(25).
