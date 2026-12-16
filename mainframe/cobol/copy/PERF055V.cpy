      * ==================================================================
      * COPYBOOK : PERF055V - EMEA1FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF055V.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(16).
           05  PERF-CANCELLED-FLAG        PIC X.
           05  PERF-REMARKS               PIC X(120).
           05  PERF-COUNTRY-CODE          PIC X(2).
           05  PERF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERF-INSURED-NAME          PIC X(60).
           05  PERF-APPROVED-FLAG         PIC X.
           05  PERF-CONTACT-EMAIL         PIC X(80).
           05  PERF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERF-UPDATED-TS            PIC X(26).
           05  PERF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERF-PORT-OF-DISCHARGE     PIC X(5).
           05  PERF-FILLER          PIC X(35).
