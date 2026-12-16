      * ==================================================================
      * COPYBOOK : JOUP05PQ - APAC1PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP05PQ.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(16).
           05  JOUP-TREATY-REF            PIC X(12).
           05  JOUP-REMARKS               PIC X(120).
           05  JOUP-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUP-CARGO-CLASS           PIC X(4).
           05  JOUP-PRIORITY              PIC S9(9) COMP.
           05  JOUP-PORT-OF-LOADING       PIC X(5).
           05  JOUP-CREATED-BY            PIC X(12).
           05  JOUP-STATUS-CODE           PIC X(3).
           05  JOUP-EXPIRY-DATE           PIC 9(8).
           05  JOUP-EXPIRY-DATE-R REDEFINES JOUP-EXPIRY-DATE.
               10  JOUP-YYYY  PIC 9(4).
               10  JOUP-MM    PIC 99.
               10  JOUP-DD    PIC 99.
           05  JOUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUP-SURVEYOR-REF          PIC X(12).
           05  JOUP-FILLER          PIC X(30).
