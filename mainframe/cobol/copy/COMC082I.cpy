      * ==================================================================
      * COPYBOOK : COMC082I - GULF1CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC082I.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(12).
           05  COMC-CARGO-CLASS           PIC X(4).
           05  COMC-VESSEL-NAME           PIC X(40).
           05  COMC-CANCELLED-FLAG        PIC X.
           05  COMC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMC-REMARKS               PIC X(120).
           05  COMC-STATUS-CODE           PIC X(3).
           05  COMC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMC-TREATY-REF            PIC X(12).
           05  COMC-CREATED-BY            PIC X(12).
           05  COMC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMC-FILLER          PIC X(34).
