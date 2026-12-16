      * ==================================================================
      * COPYBOOK : PERF01TV - AMER FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF01TV.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(10).
           05  PERF-SETTLEMENT-DATE       PIC 9(8).
           05  PERF-SETTLEMENT-DATE-R REDEFINES PERF-SETTLEMENT-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-LINE-COUNT            PIC S9(9) COMP.
           05  PERF-CARGO-CLASS           PIC X(4).
           05  PERF-QUANTITY              PIC S9(9) COMP.
           05  PERF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERF-CANCELLED-FLAG        PIC X.
           05  PERF-APPROVED-FLAG         PIC X.
           05  PERF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERF-VESSEL-NAME           PIC X(40).
           05  PERF-FILLER          PIC X(35).
