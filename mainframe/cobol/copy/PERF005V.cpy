      * ==================================================================
      * COPYBOOK : PERF005V - FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF005V.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(12).
           05  PERF-INSURED-NAME          PIC X(60).
           05  PERF-PERIL-CODE            PIC X(4).
           05  PERF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERF-APPROVED-FLAG         PIC X.
           05  PERF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERF-SETTLEMENT-DATE       PIC 9(8).
           05  PERF-SETTLEMENT-DATE-R REDEFINES PERF-SETTLEMENT-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-REMARKS               PIC X(120).
           05  PERF-FILLER          PIC X(35).
