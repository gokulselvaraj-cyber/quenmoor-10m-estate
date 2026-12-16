      * ==================================================================
      * COPYBOOK : PERF06TV - NORDIC1FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF06TV.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(10).
           05  PERF-APPROVED-FLAG         PIC X.
           05  PERF-VESSEL-NAME           PIC X(40).
           05  PERF-LINE-COUNT            PIC S9(9) COMP.
           05  PERF-EFFECTIVE-DATE        PIC 9(8).
           05  PERF-EFFECTIVE-DATE-R REDEFINES PERF-EFFECTIVE-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-CREATED-TS            PIC X(26).
           05  PERF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERF-UPDATED-TS            PIC X(26).
           05  PERF-QUANTITY              PIC S9(9) COMP.
           05  PERF-FILLER          PIC X(35).
