      * ==================================================================
      * COPYBOOK : STAT0129 - EMEA TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT0129.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(10).
           05  STAT-PORT-OF-DISCHARGE     PIC X(5).
           05  STAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAT-COUNTRY-CODE          PIC X(2).
           05  STAT-SURVEYOR-REF          PIC X(12).
           05  STAT-BROKER-REF            PIC X(14).
           05  STAT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAT-PORT-OF-LOADING       PIC X(5).
           05  STAT-EFFECTIVE-DATE        PIC 9(8).
           05  STAT-EFFECTIVE-DATE-R REDEFINES STAT-EFFECTIVE-DATE.
               10  STAT-YYYY  PIC 9(4).
               10  STAT-MM    PIC 99.
               10  STAT-DD    PIC 99.
           05  STAT-INSURED-NAME          PIC X(60).
           05  STAT-FILLER          PIC X(25).
