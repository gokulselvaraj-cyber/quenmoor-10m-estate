      * ==================================================================
      * COPYBOOK : STAT04Y9 - LEVANT TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT04Y9.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(10).
           05  STAT-PERIL-CODE            PIC X(4).
           05  STAT-VESSEL-NAME           PIC X(40).
           05  STAT-LINE-COUNT            PIC S9(9) COMP.
           05  STAT-PRIORITY              PIC S9(9) COMP.
           05  STAT-CREATED-TS            PIC X(26).
           05  STAT-COUNTRY-CODE          PIC X(2).
           05  STAT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAT-EFFECTIVE-DATE        PIC 9(8).
           05  STAT-EFFECTIVE-DATE-R REDEFINES STAT-EFFECTIVE-DATE.
               10  STAT-YYYY  PIC 9(4).
               10  STAT-MM    PIC 99.
               10  STAT-DD    PIC 99.
           05  STAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAT-FILLER          PIC X(25).
