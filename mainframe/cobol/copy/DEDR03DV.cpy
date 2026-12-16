      * ==================================================================
      * COPYBOOK : DEDR03DV - GULF REINSURANCE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDR03DV.
           05  DEDR-REC-TYPE        PIC X(2).
           05  DEDR-DEDUCTIBLE-NO         PIC X(12).
           05  DEDR-REINSURANCE-REF       PIC X(12).
           05  DEDR-UPDATED-TS            PIC X(26).
           05  DEDR-SURVEYOR-REF          PIC X(12).
           05  DEDR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDR-PERIL-CODE            PIC X(4).
           05  DEDR-CURRENCY-CODE         PIC X(3).
           05  DEDR-CREATED-TS            PIC X(26).
           05  DEDR-EFFECTIVE-DATE        PIC 9(8).
           05  DEDR-EFFECTIVE-DATE-R REDEFINES DEDR-EFFECTIVE-DATE.
               10  DEDR-YYYY  PIC 9(4).
               10  DEDR-MM    PIC 99.
               10  DEDR-DD    PIC 99.
           05  DEDR-FILLER          PIC X(35).
