      * ==================================================================
      * COPYBOOK : JOUP02DQ - NORDIC PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP02DQ.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(12).
           05  JOUP-PERIL-CODE            PIC X(4).
           05  JOUP-CREATED-TS            PIC X(26).
           05  JOUP-EFFECTIVE-DATE        PIC 9(8).
           05  JOUP-EFFECTIVE-DATE-R REDEFINES JOUP-EFFECTIVE-DATE.
               10  JOUP-YYYY  PIC 9(4).
               10  JOUP-MM    PIC 99.
               10  JOUP-DD    PIC 99.
           05  JOUP-PORT-OF-LOADING       PIC X(5).
           05  JOUP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUP-LIEN-FLAG             PIC X.
           05  JOUP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUP-EXPIRY-DATE           PIC 9(8).
           05  JOUP-EXPIRY-DATE-R REDEFINES JOUP-EXPIRY-DATE.
               10  JOUP-YYYY  PIC 9(4).
               10  JOUP-MM    PIC 99.
               10  JOUP-DD    PIC 99.
           05  JOUP-FILLER          PIC X(30).
