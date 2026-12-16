      * ==================================================================
      * COPYBOOK : ALLH006M - HULL ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLH006M.
           05  ALLH-REC-TYPE        PIC X(2).
           05  ALLH-ALLOCATION-NO         PIC X(12).
           05  ALLH-HULL-REF              PIC X(12).
           05  ALLH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLH-CARGO-CLASS           PIC X(4).
           05  ALLH-EFFECTIVE-DATE        PIC 9(8).
           05  ALLH-EFFECTIVE-DATE-R REDEFINES ALLH-EFFECTIVE-DATE.
               10  ALLH-YYYY  PIC 9(4).
               10  ALLH-MM    PIC 99.
               10  ALLH-DD    PIC 99.
           05  ALLH-COUNTRY-CODE          PIC X(2).
           05  ALLH-APPROVED-FLAG         PIC X.
           05  ALLH-CANCELLED-FLAG        PIC X.
           05  ALLH-QUANTITY              PIC S9(9) COMP.
           05  ALLH-PRIORITY              PIC S9(9) COMP.
           05  ALLH-INSURED-NAME          PIC X(60).
           05  ALLH-FILLER          PIC X(38).
