      * ==================================================================
      * COPYBOOK : EXPS07KX - IBERIA1STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS07KX.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(10).
           05  EXPS-INSURED-NAME          PIC X(60).
           05  EXPS-CREATED-TS            PIC X(26).
           05  EXPS-STATUS-CODE           PIC X(3).
           05  EXPS-CARGO-CLASS           PIC X(4).
           05  EXPS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPS-QUANTITY              PIC S9(9) COMP.
           05  EXPS-SETTLEMENT-DATE       PIC 9(8).
           05  EXPS-SETTLEMENT-DATE-R REDEFINES EXPS-SETTLEMENT-DATE.
               10  EXPS-YYYY  PIC 9(4).
               10  EXPS-MM    PIC 99.
               10  EXPS-DD    PIC 99.
           05  EXPS-FILLER          PIC X(25).
