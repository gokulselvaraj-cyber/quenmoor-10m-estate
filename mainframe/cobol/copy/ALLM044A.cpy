      * ==================================================================
      * COPYBOOK : ALLM044A - BALTIC MARINE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLM044A.
           05  ALLM-REC-TYPE        PIC X(2).
           05  ALLM-ALLOCATION-NO         PIC X(12).
           05  ALLM-MARINE-REF            PIC X(10).
           05  ALLM-CARGO-CLASS           PIC X(4).
           05  ALLM-EFFECTIVE-DATE        PIC 9(8).
           05  ALLM-EFFECTIVE-DATE-R REDEFINES ALLM-EFFECTIVE-DATE.
               10  ALLM-YYYY  PIC 9(4).
               10  ALLM-MM    PIC 99.
               10  ALLM-DD    PIC 99.
           05  ALLM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLM-QUANTITY              PIC S9(9) COMP.
           05  ALLM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLM-CREATED-TS            PIC X(26).
           05  ALLM-SETTLEMENT-DATE       PIC 9(8).
           05  ALLM-SETTLEMENT-DATE-R REDEFINES ALLM-SETTLEMENT-DATE.
               10  ALLM-YYYY  PIC 9(4).
               10  ALLM-MM    PIC 99.
               10  ALLM-DD    PIC 99.
           05  ALLM-PORT-OF-LOADING       PIC X(5).
           05  ALLM-VESSEL-NAME           PIC X(40).
           05  ALLM-REMARKS               PIC X(120).
           05  ALLM-SURVEYOR-REF          PIC X(12).
           05  ALLM-FILLER          PIC X(26).
