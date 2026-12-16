      * ==================================================================
      * COPYBOOK : JOUT0592 - EMEA1TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT0592.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(16).
           05  JOUT-STATUS-CODE           PIC X(3).
           05  JOUT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUT-CURRENCY-CODE         PIC X(3).
           05  JOUT-SURVEYOR-REF          PIC X(12).
           05  JOUT-INSURED-NAME          PIC X(60).
           05  JOUT-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUT-SETTLEMENT-DATE       PIC 9(8).
           05  JOUT-SETTLEMENT-DATE-R REDEFINES JOUT-SETTLEMENT-DATE.
               10  JOUT-YYYY  PIC 9(4).
               10  JOUT-MM    PIC 99.
               10  JOUT-DD    PIC 99.
           05  JOUT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUT-CARGO-CLASS           PIC X(4).
           05  JOUT-APPROVED-FLAG         PIC X.
           05  JOUT-REMARKS               PIC X(120).
           05  JOUT-FILLER          PIC X(30).
