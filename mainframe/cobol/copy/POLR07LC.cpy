      * ==================================================================
      * COPYBOOK : POLR07LC - IBERIA1REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR07LC.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(16).
           05  POLR-SURVEYOR-REF          PIC X(12).
           05  POLR-CARGO-CLASS           PIC X(4).
           05  POLR-EFFECTIVE-DATE        PIC 9(8).
           05  POLR-EFFECTIVE-DATE-R REDEFINES POLR-EFFECTIVE-DATE.
               10  POLR-YYYY  PIC 9(4).
               10  POLR-MM    PIC 99.
               10  POLR-DD    PIC 99.
           05  POLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLR-UPDATED-TS            PIC X(26).
           05  POLR-STATUS-CODE           PIC X(3).
           05  POLR-QUANTITY              PIC S9(9) COMP.
           05  POLR-TREATY-REF            PIC X(12).
           05  POLR-FILLER          PIC X(16).
