      * ==================================================================
      * COPYBOOK : SETP004F - PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP004F.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(16).
           05  SETP-SURVEYOR-REF          PIC X(12).
           05  SETP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETP-CREATED-TS            PIC X(26).
           05  SETP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETP-VOYAGE-REF            PIC X(16).
           05  SETP-CURRENCY-CODE         PIC X(3).
           05  SETP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETP-FILLER          PIC X(31).
