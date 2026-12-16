      * ==================================================================
      * COPYBOOK : STAT0769 - NORDIC1TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT0769.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(10).
           05  STAT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAT-CURRENCY-CODE         PIC X(3).
           05  STAT-CONTACT-EMAIL         PIC X(80).
           05  STAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAT-PERIL-CODE            PIC X(4).
           05  STAT-REMARKS               PIC X(120).
           05  STAT-STATUS-CODE           PIC X(3).
           05  STAT-BROKER-REF            PIC X(14).
           05  STAT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAT-EFFECTIVE-DATE        PIC 9(8).
           05  STAT-EFFECTIVE-DATE-R REDEFINES STAT-EFFECTIVE-DATE.
               10  STAT-YYYY  PIC 9(4).
               10  STAT-MM    PIC 99.
               10  STAT-DD    PIC 99.
           05  STAT-FILLER          PIC X(25).
