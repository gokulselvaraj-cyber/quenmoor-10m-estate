      * ==================================================================
      * COPYBOOK : JOUP055Q - EMEA1PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP055Q.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(16).
           05  JOUP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUP-LINE-COUNT            PIC S9(9) COMP.
           05  JOUP-TREATY-REF            PIC X(12).
           05  JOUP-PERIL-CODE            PIC X(4).
           05  JOUP-COUNTRY-CODE          PIC X(2).
           05  JOUP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUP-PRIORITY              PIC S9(9) COMP.
           05  JOUP-VESSEL-NAME           PIC X(40).
           05  JOUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUP-FILLER          PIC X(30).
