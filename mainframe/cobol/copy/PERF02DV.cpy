      * ==================================================================
      * COPYBOOK : PERF02DV - NORDIC FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF02DV.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(10).
           05  PERF-UPDATED-TS            PIC X(26).
           05  PERF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERF-EFFECTIVE-DATE        PIC 9(8).
           05  PERF-EFFECTIVE-DATE-R REDEFINES PERF-EFFECTIVE-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-REMARKS               PIC X(120).
           05  PERF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERF-COUNTRY-CODE          PIC X(2).
           05  PERF-STATUS-CODE           PIC X(3).
           05  PERF-CANCELLED-FLAG        PIC X.
           05  PERF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERF-SETTLEMENT-DATE       PIC 9(8).
           05  PERF-SETTLEMENT-DATE-R REDEFINES PERF-SETTLEMENT-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-CURRENCY-CODE         PIC X(3).
           05  PERF-FILLER          PIC X(35).
