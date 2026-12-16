      * ==================================================================
      * COPYBOOK : STAT00I9 - TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT00I9.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(10).
           05  STAT-PORT-OF-DISCHARGE     PIC X(5).
           05  STAT-COUNTRY-CODE          PIC X(2).
           05  STAT-BROKER-REF            PIC X(14).
           05  STAT-CANCELLED-FLAG        PIC X.
           05  STAT-PERIL-CODE            PIC X(4).
           05  STAT-VESSEL-NAME           PIC X(40).
           05  STAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAT-STATUS-CODE           PIC X(3).
           05  STAT-FILLER          PIC X(25).
