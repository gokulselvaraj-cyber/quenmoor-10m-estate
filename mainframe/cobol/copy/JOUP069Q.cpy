      * ==================================================================
      * COPYBOOK : JOUP069Q - AMER1PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP069Q.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(10).
           05  JOUP-CANCELLED-FLAG        PIC X.
           05  JOUP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUP-CREATED-BY            PIC X(12).
           05  JOUP-APPROVED-FLAG         PIC X.
           05  JOUP-SURVEYOR-REF          PIC X(12).
           05  JOUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUP-INSURED-NAME          PIC X(60).
           05  JOUP-VOYAGE-REF            PIC X(16).
           05  JOUP-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUP-FILLER          PIC X(30).
