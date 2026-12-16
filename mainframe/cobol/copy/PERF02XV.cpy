      * ==================================================================
      * COPYBOOK : PERF02XV - IBERIA FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF02XV.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(12).
           05  PERF-EXPIRY-DATE           PIC 9(8).
           05  PERF-EXPIRY-DATE-R REDEFINES PERF-EXPIRY-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-VESSEL-NAME           PIC X(40).
           05  PERF-TREATY-REF            PIC X(12).
           05  PERF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERF-SETTLEMENT-DATE       PIC 9(8).
           05  PERF-SETTLEMENT-DATE-R REDEFINES PERF-SETTLEMENT-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-FILLER          PIC X(35).
