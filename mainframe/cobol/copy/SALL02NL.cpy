      * ==================================================================
      * COPYBOOK : SALL02NL - NORDIC LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL02NL.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(12).
           05  SALL-BROKER-REF            PIC X(14).
           05  SALL-SURVEYOR-REF          PIC X(12).
           05  SALL-PERIL-CODE            PIC X(4).
           05  SALL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALL-CREATED-BY            PIC X(12).
           05  SALL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALL-CREATED-TS            PIC X(26).
           05  SALL-EFFECTIVE-DATE        PIC 9(8).
           05  SALL-EFFECTIVE-DATE-R REDEFINES SALL-EFFECTIVE-DATE.
               10  SALL-YYYY  PIC 9(4).
               10  SALL-MM    PIC 99.
               10  SALL-DD    PIC 99.
           05  SALL-FILLER          PIC X(25).
