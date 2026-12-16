      * ==================================================================
      * COPYBOOK : JOUP00PQ - EMEA PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP00PQ.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(16).
           05  JOUP-CARGO-CLASS           PIC X(4).
           05  JOUP-PRIORITY              PIC S9(9) COMP.
           05  JOUP-COUNTRY-CODE          PIC X(2).
           05  JOUP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUP-CREATED-BY            PIC X(12).
           05  JOUP-LIEN-FLAG             PIC X.
           05  JOUP-CURRENCY-CODE         PIC X(3).
           05  JOUP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUP-FILLER          PIC X(30).
