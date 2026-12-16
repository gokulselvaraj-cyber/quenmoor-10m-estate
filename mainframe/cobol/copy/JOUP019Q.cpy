      * ==================================================================
      * COPYBOOK : JOUP019Q - APAC PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP019Q.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(12).
           05  JOUP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUP-STATUS-CODE           PIC X(3).
           05  JOUP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUP-APPROVED-FLAG         PIC X.
           05  JOUP-REMARKS               PIC X(120).
           05  JOUP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUP-QUANTITY              PIC S9(9) COMP.
           05  JOUP-UPDATED-TS            PIC X(26).
           05  JOUP-EFFECTIVE-DATE        PIC 9(8).
           05  JOUP-EFFECTIVE-DATE-R REDEFINES JOUP-EFFECTIVE-DATE.
               10  JOUP-YYYY  PIC 9(4).
               10  JOUP-MM    PIC 99.
               10  JOUP-DD    PIC 99.
           05  JOUP-CANCELLED-FLAG        PIC X.
           05  JOUP-FILLER          PIC X(30).
