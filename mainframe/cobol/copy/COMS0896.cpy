      * ==================================================================
      * COPYBOOK : COMS0896 - GULF1STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS0896.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(10).
           05  COMS-LIEN-FLAG             PIC X.
           05  COMS-PERIL-CODE            PIC X(4).
           05  COMS-QUANTITY              PIC S9(9) COMP.
           05  COMS-CURRENCY-CODE         PIC X(3).
           05  COMS-CARGO-CLASS           PIC X(4).
           05  COMS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMS-INSURED-NAME          PIC X(60).
           05  COMS-FILLER          PIC X(34).
