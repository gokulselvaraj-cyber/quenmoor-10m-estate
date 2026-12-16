      * ==================================================================
      * COPYBOOK : CLAL06OU - NORDIC1LIABILITY CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL06OU.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAUSE-NO             PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-CURRENCY-CODE         PIC X(3).
           05  CLAL-CARGO-CLASS           PIC X(4).
           05  CLAL-EFFECTIVE-DATE        PIC 9(8).
           05  CLAL-EFFECTIVE-DATE-R REDEFINES CLAL-EFFECTIVE-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-PORT-OF-LOADING       PIC X(5).
           05  CLAL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAL-CREATED-TS            PIC X(26).
           05  CLAL-PRIORITY              PIC S9(9) COMP.
           05  CLAL-SURVEYOR-REF          PIC X(12).
           05  CLAL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAL-LINE-COUNT            PIC S9(9) COMP.
           05  CLAL-BROKER-REF            PIC X(14).
           05  CLAL-FILLER          PIC X(22).
