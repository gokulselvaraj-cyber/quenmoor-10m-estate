      * ==================================================================
      * COPYBOOK : SURC05XS - APAC1CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC05XS.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(16).
           05  SURC-CREATED-TS            PIC X(26).
           05  SURC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURC-REMARKS               PIC X(120).
           05  SURC-INSURED-NAME          PIC X(60).
           05  SURC-SURVEYOR-REF          PIC X(12).
           05  SURC-QUANTITY              PIC S9(9) COMP.
           05  SURC-VOYAGE-REF            PIC X(16).
           05  SURC-EFFECTIVE-DATE        PIC 9(8).
           05  SURC-EFFECTIVE-DATE-R REDEFINES SURC-EFFECTIVE-DATE.
               10  SURC-YYYY  PIC 9(4).
               10  SURC-MM    PIC 99.
               10  SURC-DD    PIC 99.
           05  SURC-CARGO-CLASS           PIC X(4).
           05  SURC-PERIL-CODE            PIC X(4).
           05  SURC-FILLER          PIC X(32).
