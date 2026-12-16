      * ==================================================================
      * COPYBOOK : SETP05OF - APAC1PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP05OF.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(12).
           05  SETP-TREATY-REF            PIC X(12).
           05  SETP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETP-STATUS-CODE           PIC X(3).
           05  SETP-CARGO-CLASS           PIC X(4).
           05  SETP-SURVEYOR-REF          PIC X(12).
           05  SETP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETP-CANCELLED-FLAG        PIC X.
           05  SETP-CREATED-BY            PIC X(12).
           05  SETP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETP-FILLER          PIC X(31).
