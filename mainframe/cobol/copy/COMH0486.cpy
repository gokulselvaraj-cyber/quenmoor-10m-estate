      * ==================================================================
      * COPYBOOK : COMH0486 - BALTIC HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH0486.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(10).
           05  COMH-QUANTITY              PIC S9(9) COMP.
           05  COMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMH-CARGO-CLASS           PIC X(4).
           05  COMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMH-VESSEL-NAME           PIC X(40).
           05  COMH-STATUS-CODE           PIC X(3).
           05  COMH-FILLER          PIC X(22).
