      * ==================================================================
      * COPYBOOK : PERF04LV - LEVANT FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF04LV.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(12).
           05  PERF-PERIL-CODE            PIC X(4).
           05  PERF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERF-PRIORITY              PIC S9(9) COMP.
           05  PERF-BROKER-REF            PIC X(14).
           05  PERF-APPROVED-FLAG         PIC X.
           05  PERF-CURRENCY-CODE         PIC X(3).
           05  PERF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERF-LIEN-FLAG             PIC X.
           05  PERF-VOYAGE-REF            PIC X(16).
           05  PERF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERF-FILLER          PIC X(35).
