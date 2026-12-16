      * ==================================================================
      * COPYBOOK : RECH05OZ - APAC1HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH05OZ.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(10).
           05  RECH-CANCELLED-FLAG        PIC X.
           05  RECH-PORT-OF-LOADING       PIC X(5).
           05  RECH-UPDATED-TS            PIC X(26).
           05  RECH-PERIL-CODE            PIC X(4).
           05  RECH-SURVEYOR-REF          PIC X(12).
           05  RECH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECH-LINE-COUNT            PIC S9(9) COMP.
           05  RECH-EFFECTIVE-DATE        PIC 9(8).
           05  RECH-EFFECTIVE-DATE-R REDEFINES RECH-EFFECTIVE-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-FILLER          PIC X(27).
