      * ==================================================================
      * COPYBOOK : BORI06E9 - AMER1INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI06E9.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(16).
           05  BORI-REMARKS               PIC X(120).
           05  BORI-CREATED-TS            PIC X(26).
           05  BORI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORI-EFFECTIVE-DATE        PIC 9(8).
           05  BORI-EFFECTIVE-DATE-R REDEFINES BORI-EFFECTIVE-DATE.
               10  BORI-YYYY  PIC 9(4).
               10  BORI-MM    PIC 99.
               10  BORI-DD    PIC 99.
           05  BORI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORI-CANCELLED-FLAG        PIC X.
           05  BORI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORI-FILLER          PIC X(25).
