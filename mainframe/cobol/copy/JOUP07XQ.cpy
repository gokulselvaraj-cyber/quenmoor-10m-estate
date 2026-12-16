      * ==================================================================
      * COPYBOOK : JOUP07XQ - GULF1PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP07XQ.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(10).
           05  JOUP-QUANTITY              PIC S9(9) COMP.
           05  JOUP-CREATED-BY            PIC X(12).
           05  JOUP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUP-SURVEYOR-REF          PIC X(12).
           05  JOUP-LIEN-FLAG             PIC X.
           05  JOUP-CARGO-CLASS           PIC X(4).
           05  JOUP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUP-FILLER          PIC X(30).
