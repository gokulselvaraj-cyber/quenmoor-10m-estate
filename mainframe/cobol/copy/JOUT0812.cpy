      * ==================================================================
      * COPYBOOK : JOUT0812 - GULF1TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT0812.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(10).
           05  JOUT-LINE-COUNT            PIC S9(9) COMP.
           05  JOUT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUT-COUNTRY-CODE          PIC X(2).
           05  JOUT-VOYAGE-REF            PIC X(16).
           05  JOUT-SURVEYOR-REF          PIC X(12).
           05  JOUT-CARGO-CLASS           PIC X(4).
           05  JOUT-CANCELLED-FLAG        PIC X.
           05  JOUT-TREATY-REF            PIC X(12).
           05  JOUT-FILLER          PIC X(30).
