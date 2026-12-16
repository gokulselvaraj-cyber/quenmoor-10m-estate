      * ==================================================================
      * COPYBOOK : STAT02Q9 - NORDIC TRANSIT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAT02Q9.
           05  STAT-REC-TYPE        PIC X(2).
           05  STAT-STATEMENT-NO          PIC X(12).
           05  STAT-TRANSIT-REF           PIC X(16).
           05  STAT-CREATED-BY            PIC X(12).
           05  STAT-APPROVED-FLAG         PIC X.
           05  STAT-CONTACT-EMAIL         PIC X(80).
           05  STAT-INSURED-NAME          PIC X(60).
           05  STAT-CARGO-CLASS           PIC X(4).
           05  STAT-REMARKS               PIC X(120).
           05  STAT-LIEN-FLAG             PIC X.
           05  STAT-SURVEYOR-REF          PIC X(12).
           05  STAT-PERIL-CODE            PIC X(4).
           05  STAT-UPDATED-TS            PIC X(26).
           05  STAT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAT-STATUS-CODE           PIC X(3).
           05  STAT-FILLER          PIC X(25).
