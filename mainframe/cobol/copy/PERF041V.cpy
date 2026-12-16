      * ==================================================================
      * COPYBOOK : PERF041V - BALTIC FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF041V.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(10).
           05  PERF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERF-CARGO-CLASS           PIC X(4).
           05  PERF-BROKER-REF            PIC X(14).
           05  PERF-COUNTRY-CODE          PIC X(2).
           05  PERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERF-EFFECTIVE-DATE        PIC 9(8).
           05  PERF-EFFECTIVE-DATE-R REDEFINES PERF-EFFECTIVE-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-VESSEL-NAME           PIC X(40).
           05  PERF-CREATED-BY            PIC X(12).
           05  PERF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERF-FILLER          PIC X(35).
