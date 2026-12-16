      * ==================================================================
      * COPYBOOK : PERF00PV - EMEA FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF00PV.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(12).
           05  PERF-EFFECTIVE-DATE        PIC 9(8).
           05  PERF-EFFECTIVE-DATE-R REDEFINES PERF-EFFECTIVE-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERF-TREATY-REF            PIC X(12).
           05  PERF-PORT-OF-DISCHARGE     PIC X(5).
           05  PERF-CANCELLED-FLAG        PIC X.
           05  PERF-PORT-OF-LOADING       PIC X(5).
           05  PERF-CREATED-BY            PIC X(12).
           05  PERF-QUANTITY              PIC S9(9) COMP.
           05  PERF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERF-FILLER          PIC X(35).
