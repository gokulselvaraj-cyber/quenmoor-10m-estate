      * ==================================================================
      * COPYBOOK : EXPS05WX - APAC1STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS05WX.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(12).
           05  EXPS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPS-TREATY-REF            PIC X(12).
           05  EXPS-PERIL-CODE            PIC X(4).
           05  EXPS-VOYAGE-REF            PIC X(16).
           05  EXPS-EFFECTIVE-DATE        PIC 9(8).
           05  EXPS-EFFECTIVE-DATE-R REDEFINES EXPS-EFFECTIVE-DATE.
               10  EXPS-YYYY  PIC 9(4).
               10  EXPS-MM    PIC 99.
               10  EXPS-DD    PIC 99.
           05  EXPS-EXPIRY-DATE           PIC 9(8).
           05  EXPS-EXPIRY-DATE-R REDEFINES EXPS-EXPIRY-DATE.
               10  EXPS-YYYY  PIC 9(4).
               10  EXPS-MM    PIC 99.
               10  EXPS-DD    PIC 99.
           05  EXPS-SURVEYOR-REF          PIC X(12).
           05  EXPS-REMARKS               PIC X(120).
           05  EXPS-CURRENCY-CODE         PIC X(3).
           05  EXPS-SETTLEMENT-DATE       PIC 9(8).
           05  EXPS-SETTLEMENT-DATE-R REDEFINES EXPS-SETTLEMENT-DATE.
               10  EXPS-YYYY  PIC 9(4).
               10  EXPS-MM    PIC 99.
               10  EXPS-DD    PIC 99.
           05  EXPS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPS-FILLER          PIC X(25).
