      * ==================================================================
      * COPYBOOK : JOUT0312 - IBERIA TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT0312.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(10).
           05  JOUT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUT-PRIORITY              PIC S9(9) COMP.
           05  JOUT-SURVEYOR-REF          PIC X(12).
           05  JOUT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUT-BROKER-REF            PIC X(14).
           05  JOUT-QUANTITY              PIC S9(9) COMP.
           05  JOUT-INSURED-NAME          PIC X(60).
           05  JOUT-APPROVED-FLAG         PIC X.
           05  JOUT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUT-FILLER          PIC X(30).
