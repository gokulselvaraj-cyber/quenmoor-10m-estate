      * ==================================================================
      * COPYBOOK : DEDP05GV - EMEA1PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP05GV.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(10).
           05  DEDP-CARGO-CLASS           PIC X(4).
           05  DEDP-UPDATED-TS            PIC X(26).
           05  DEDP-BROKER-REF            PIC X(14).
           05  DEDP-PORT-OF-LOADING       PIC X(5).
           05  DEDP-CANCELLED-FLAG        PIC X.
           05  DEDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDP-STATUS-CODE           PIC X(3).
           05  DEDP-CREATED-TS            PIC X(26).
           05  DEDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDP-TREATY-REF            PIC X(12).
           05  DEDP-QUANTITY              PIC S9(9) COMP.
           05  DEDP-FILLER          PIC X(23).
