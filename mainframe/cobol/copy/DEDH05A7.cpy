      * ==================================================================
      * COPYBOOK : DEDH05A7 - EMEA1HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH05A7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(12).
           05  DEDH-STATUS-CODE           PIC X(3).
           05  DEDH-REMARKS               PIC X(120).
           05  DEDH-CURRENCY-CODE         PIC X(3).
           05  DEDH-EXPIRY-DATE           PIC 9(8).
           05  DEDH-EXPIRY-DATE-R REDEFINES DEDH-EXPIRY-DATE.
               10  DEDH-YYYY  PIC 9(4).
               10  DEDH-MM    PIC 99.
               10  DEDH-DD    PIC 99.
           05  DEDH-CARGO-CLASS           PIC X(4).
           05  DEDH-LIEN-FLAG             PIC X.
           05  DEDH-APPROVED-FLAG         PIC X.
           05  DEDH-SETTLEMENT-DATE       PIC 9(8).
           05  DEDH-SETTLEMENT-DATE-R REDEFINES DEDH-SETTLEMENT-DATE.
               10  DEDH-YYYY  PIC 9(4).
               10  DEDH-MM    PIC 99.
               10  DEDH-DD    PIC 99.
           05  DEDH-PRIORITY              PIC S9(9) COMP.
           05  DEDH-CREATED-BY            PIC X(12).
           05  DEDH-FILLER          PIC X(23).
