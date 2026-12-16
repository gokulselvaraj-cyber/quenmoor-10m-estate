      * ==================================================================
      * COPYBOOK : JOUT04P2 - LEVANT TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT04P2.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(16).
           05  JOUT-PERIL-CODE            PIC X(4).
           05  JOUT-PORT-OF-LOADING       PIC X(5).
           05  JOUT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUT-SURVEYOR-REF          PIC X(12).
           05  JOUT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUT-INSURED-NAME          PIC X(60).
           05  JOUT-LINE-COUNT            PIC S9(9) COMP.
           05  JOUT-STATUS-CODE           PIC X(3).
           05  JOUT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUT-FILLER          PIC X(30).
