      * ==================================================================
      * COPYBOOK : PERF07DV - IBERIA1FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF07DV.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(10).
           05  PERF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERF-CREATED-TS            PIC X(26).
           05  PERF-QUANTITY              PIC S9(9) COMP.
           05  PERF-LINE-COUNT            PIC S9(9) COMP.
           05  PERF-TREATY-REF            PIC X(12).
           05  PERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERF-CURRENCY-CODE         PIC X(3).
           05  PERF-SURVEYOR-REF          PIC X(12).
           05  PERF-FILLER          PIC X(35).
