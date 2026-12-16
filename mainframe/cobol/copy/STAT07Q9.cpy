      * ==================================================================
      * COPYBOOK : STAT07Q9 - IBERIA1TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT07Q9.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(16).
           05  STAT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAT-REMARKS               PIC X(120).
           05  STAT-COUNTRY-CODE          PIC X(2).
           05  STAT-EFFECTIVE-DATE        PIC 9(8).
           05  STAT-EFFECTIVE-DATE-R REDEFINES STAT-EFFECTIVE-DATE.
               10  STAT-YYYY  PIC 9(4).
               10  STAT-MM    PIC 99.
               10  STAT-DD    PIC 99.
           05  STAT-STATUS-CODE           PIC X(3).
           05  STAT-CREATED-BY            PIC X(12).
           05  STAT-PORT-OF-LOADING       PIC X(5).
           05  STAT-PORT-OF-DISCHARGE     PIC X(5).
           05  STAT-QUANTITY              PIC S9(9) COMP.
           05  STAT-CARGO-CLASS           PIC X(4).
           05  STAT-SETTLEMENT-DATE       PIC 9(8).
           05  STAT-SETTLEMENT-DATE-R REDEFINES STAT-SETTLEMENT-DATE.
               10  STAT-YYYY  PIC 9(4).
               10  STAT-MM    PIC 99.
               10  STAT-DD    PIC 99.
           05  STAT-FILLER          PIC X(25).
