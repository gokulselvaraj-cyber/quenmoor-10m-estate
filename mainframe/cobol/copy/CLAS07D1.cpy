      * ==================================================================
      * COPYBOOK : CLAS07D1 - IBERIA1STORAGE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS07D1.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAIM-NO              PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(10).
           05  CLAS-SETTLEMENT-DATE       PIC 9(8).
           05  CLAS-SETTLEMENT-DATE-R REDEFINES CLAS-SETTLEMENT-DATE.
               10  CLAS-YYYY  PIC 9(4).
               10  CLAS-MM    PIC 99.
               10  CLAS-DD    PIC 99.
           05  CLAS-VESSEL-NAME           PIC X(40).
           05  CLAS-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAS-CARGO-CLASS           PIC X(4).
           05  CLAS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAS-INSURED-NAME          PIC X(60).
           05  CLAS-FILLER          PIC X(29).
