      * ==================================================================
      * COPYBOOK : JOUP02XQ - IBERIA PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP02XQ.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(16).
           05  JOUP-INSURED-NAME          PIC X(60).
           05  JOUP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUP-REMARKS               PIC X(120).
           05  JOUP-LINE-COUNT            PIC S9(9) COMP.
           05  JOUP-APPROVED-FLAG         PIC X.
           05  JOUP-CANCELLED-FLAG        PIC X.
           05  JOUP-VOYAGE-REF            PIC X(16).
           05  JOUP-PORT-OF-LOADING       PIC X(5).
           05  JOUP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUP-FILLER          PIC X(30).
