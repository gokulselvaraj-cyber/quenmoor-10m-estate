      * ==================================================================
      * COPYBOOK : PERF05PV - APAC1FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF05PV.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(10).
           05  PERF-PORT-OF-DISCHARGE     PIC X(5).
           05  PERF-UPDATED-TS            PIC X(26).
           05  PERF-APPROVED-FLAG         PIC X.
           05  PERF-TREATY-REF            PIC X(12).
           05  PERF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERF-STATUS-CODE           PIC X(3).
           05  PERF-CARGO-CLASS           PIC X(4).
           05  PERF-SURVEYOR-REF          PIC X(12).
           05  PERF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERF-CREATED-TS            PIC X(26).
           05  PERF-FILLER          PIC X(35).
