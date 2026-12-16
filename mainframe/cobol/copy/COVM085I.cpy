      * ==================================================================
      * COPYBOOK : COVM085I - GULF1MARINE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVM085I.
           05  COVM-REC-TYPE        PIC X(2).
           05  COVM-COVERAGE-NO           PIC X(12).
           05  COVM-MARINE-REF            PIC X(16).
           05  COVM-CARGO-CLASS           PIC X(4).
           05  COVM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVM-REMARKS               PIC X(120).
           05  COVM-STATUS-CODE           PIC X(3).
           05  COVM-BROKER-REF            PIC X(14).
           05  COVM-CURRENCY-CODE         PIC X(3).
           05  COVM-PERIL-CODE            PIC X(4).
           05  COVM-TREATY-REF            PIC X(12).
           05  COVM-EFFECTIVE-DATE        PIC 9(8).
           05  COVM-EFFECTIVE-DATE-R REDEFINES COVM-EFFECTIVE-DATE.
               10  COVM-YYYY  PIC 9(4).
               10  COVM-MM    PIC 99.
               10  COVM-DD    PIC 99.
           05  COVM-FILLER          PIC X(22).
