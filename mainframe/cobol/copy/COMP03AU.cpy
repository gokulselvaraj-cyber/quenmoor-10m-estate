      * ==================================================================
      * COPYBOOK : COMP03AU - IBERIA PROJECT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMP03AU.
           05  COMP-REC-TYPE        PIC X(2).
           05  COMP-COMMISSION-NO         PIC X(12).
           05  COMP-PROJECT-REF           PIC X(12).
           05  COMP-REMARKS               PIC X(120).
           05  COMP-EXPIRY-DATE           PIC 9(8).
           05  COMP-EXPIRY-DATE-R REDEFINES COMP-EXPIRY-DATE.
               10  COMP-YYYY  PIC 9(4).
               10  COMP-MM    PIC 99.
               10  COMP-DD    PIC 99.
           05  COMP-EFFECTIVE-DATE        PIC 9(8).
           05  COMP-EFFECTIVE-DATE-R REDEFINES COMP-EFFECTIVE-DATE.
               10  COMP-YYYY  PIC 9(4).
               10  COMP-MM    PIC 99.
               10  COMP-DD    PIC 99.
           05  COMP-CREATED-TS            PIC X(26).
           05  COMP-VOYAGE-REF            PIC X(16).
           05  COMP-CARGO-CLASS           PIC X(4).
           05  COMP-COUNTRY-CODE          PIC X(2).
           05  COMP-FILLER          PIC X(22).
