      * ==================================================================
      * COPYBOOK : DEDH06E7 - AMER1HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH06E7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(12).
           05  DEDH-STATUS-CODE           PIC X(3).
           05  DEDH-REMARKS               PIC X(120).
           05  DEDH-EFFECTIVE-DATE        PIC 9(8).
           05  DEDH-EFFECTIVE-DATE-R REDEFINES DEDH-EFFECTIVE-DATE.
               10  DEDH-YYYY  PIC 9(4).
               10  DEDH-MM    PIC 99.
               10  DEDH-DD    PIC 99.
           05  DEDH-BROKER-REF            PIC X(14).
           05  DEDH-APPROVED-FLAG         PIC X.
           05  DEDH-TREATY-REF            PIC X(12).
           05  DEDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDH-PERIL-CODE            PIC X(4).
           05  DEDH-FILLER          PIC X(23).
