      * ==================================================================
      * COPYBOOK : STAT04E9 - BALTIC TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT04E9.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(12).
           05  STAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAT-PERIL-CODE            PIC X(4).
           05  STAT-SURVEYOR-REF          PIC X(12).
           05  STAT-UPDATED-TS            PIC X(26).
           05  STAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAT-QUANTITY              PIC S9(9) COMP.
           05  STAT-CREATED-TS            PIC X(26).
           05  STAT-FILLER          PIC X(25).
