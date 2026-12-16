      * ==================================================================
      * COPYBOOK : DEDL05IJ - EMEA1LIABILITY DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDL05IJ.
           05  DEDL-REC-TYPE        PIC X(2).
           05  DEDL-DEDUCTIBLE-NO         PIC X(12).
           05  DEDL-LIABILITY-REF         PIC X(16).
           05  DEDL-BROKER-REF            PIC X(14).
           05  DEDL-CANCELLED-FLAG        PIC X.
           05  DEDL-CREATED-TS            PIC X(26).
           05  DEDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDL-EFFECTIVE-DATE        PIC 9(8).
           05  DEDL-EFFECTIVE-DATE-R REDEFINES DEDL-EFFECTIVE-DATE.
               10  DEDL-YYYY  PIC 9(4).
               10  DEDL-MM    PIC 99.
               10  DEDL-DD    PIC 99.
           05  DEDL-CREATED-BY            PIC X(12).
           05  DEDL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDL-REMARKS               PIC X(120).
           05  DEDL-FILLER          PIC X(35).
