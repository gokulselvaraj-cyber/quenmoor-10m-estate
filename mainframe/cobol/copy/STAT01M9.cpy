      * ==================================================================
      * COPYBOOK : STAT01M9 - APAC TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT01M9.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(10).
           05  STAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAT-CREATED-TS            PIC X(26).
           05  STAT-PORT-OF-LOADING       PIC X(5).
           05  STAT-COUNTRY-CODE          PIC X(2).
           05  STAT-PORT-OF-DISCHARGE     PIC X(5).
           05  STAT-INSURED-NAME          PIC X(60).
           05  STAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAT-CARGO-CLASS           PIC X(4).
           05  STAT-CANCELLED-FLAG        PIC X.
           05  STAT-STATUS-CODE           PIC X(3).
           05  STAT-CONTACT-EMAIL         PIC X(80).
           05  STAT-FILLER          PIC X(25).
