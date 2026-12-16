      * ==================================================================
      * COPYBOOK : ADJC04DQ - BALTIC CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC04DQ.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(10).
           05  ADJC-QUANTITY              PIC S9(9) COMP.
           05  ADJC-UPDATED-TS            PIC X(26).
           05  ADJC-CANCELLED-FLAG        PIC X.
           05  ADJC-CREATED-TS            PIC X(26).
           05  ADJC-STATUS-CODE           PIC X(3).
           05  ADJC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJC-BROKER-REF            PIC X(14).
           05  ADJC-FILLER          PIC X(30).
