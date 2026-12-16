      * ==================================================================
      * COPYBOOK : PERF03HV - GULF FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF03HV.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(10).
           05  PERF-EXPIRY-DATE           PIC 9(8).
           05  PERF-EXPIRY-DATE-R REDEFINES PERF-EXPIRY-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-CARGO-CLASS           PIC X(4).
           05  PERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERF-VOYAGE-REF            PIC X(16).
           05  PERF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERF-CREATED-BY            PIC X(12).
           05  PERF-REMARKS               PIC X(120).
           05  PERF-PORT-OF-DISCHARGE     PIC X(5).
           05  PERF-FILLER          PIC X(35).
