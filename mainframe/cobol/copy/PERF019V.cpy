      * ==================================================================
      * COPYBOOK : PERF019V - APAC FLEET PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERF019V.
           05  PERF-REC-TYPE        PIC X(2).
           05  PERF-PERIL-NO              PIC X(12).
           05  PERF-FLEET-REF             PIC X(10).
           05  PERF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERF-VESSEL-NAME           PIC X(40).
           05  PERF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERF-CONTACT-EMAIL         PIC X(80).
           05  PERF-EFFECTIVE-DATE        PIC 9(8).
           05  PERF-EFFECTIVE-DATE-R REDEFINES PERF-EFFECTIVE-DATE.
               10  PERF-YYYY  PIC 9(4).
               10  PERF-MM    PIC 99.
               10  PERF-DD    PIC 99.
           05  PERF-COUNTRY-CODE          PIC X(2).
           05  PERF-VOYAGE-REF            PIC X(16).
           05  PERF-REMARKS               PIC X(120).
           05  PERF-CREATED-BY            PIC X(12).
           05  PERF-FILLER          PIC X(35).
