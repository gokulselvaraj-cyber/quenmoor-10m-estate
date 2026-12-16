      * ==================================================================
      * COPYBOOK : JOUP07DQ - IBERIA1PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP07DQ.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(16).
           05  JOUP-VESSEL-NAME           PIC X(40).
           05  JOUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUP-SETTLEMENT-DATE       PIC 9(8).
           05  JOUP-SETTLEMENT-DATE-R REDEFINES JOUP-SETTLEMENT-DATE.
               10  JOUP-YYYY  PIC 9(4).
               10  JOUP-MM    PIC 99.
               10  JOUP-DD    PIC 99.
           05  JOUP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUP-STATUS-CODE           PIC X(3).
           05  JOUP-CREATED-TS            PIC X(26).
           05  JOUP-PRIORITY              PIC S9(9) COMP.
           05  JOUP-LINE-COUNT            PIC S9(9) COMP.
           05  JOUP-CARGO-CLASS           PIC X(4).
           05  JOUP-REMARKS               PIC X(120).
           05  JOUP-VOYAGE-REF            PIC X(16).
           05  JOUP-FILLER          PIC X(30).
