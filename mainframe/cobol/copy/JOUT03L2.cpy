      * ==================================================================
      * COPYBOOK : JOUT03L2 - GULF TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT03L2.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(12).
           05  JOUT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUT-SURVEYOR-REF          PIC X(12).
           05  JOUT-UPDATED-TS            PIC X(26).
           05  JOUT-REMARKS               PIC X(120).
           05  JOUT-APPROVED-FLAG         PIC X.
           05  JOUT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUT-LINE-COUNT            PIC S9(9) COMP.
           05  JOUT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUT-CARGO-CLASS           PIC X(4).
           05  JOUT-FILLER          PIC X(30).
