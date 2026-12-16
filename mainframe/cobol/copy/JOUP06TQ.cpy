      * ==================================================================
      * COPYBOOK : JOUP06TQ - NORDIC1PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP06TQ.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(10).
           05  JOUP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUP-EFFECTIVE-DATE        PIC 9(8).
           05  JOUP-EFFECTIVE-DATE-R REDEFINES JOUP-EFFECTIVE-DATE.
               10  JOUP-YYYY  PIC 9(4).
               10  JOUP-MM    PIC 99.
               10  JOUP-DD    PIC 99.
           05  JOUP-APPROVED-FLAG         PIC X.
           05  JOUP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUP-CREATED-TS            PIC X(26).
           05  JOUP-REMARKS               PIC X(120).
           05  JOUP-QUANTITY              PIC S9(9) COMP.
           05  JOUP-INSURED-NAME          PIC X(60).
           05  JOUP-FILLER          PIC X(30).
