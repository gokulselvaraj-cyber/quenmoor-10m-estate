      * ==================================================================
      * COPYBOOK : HOLL034N - IBERIA LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL034N.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(10).
           05  HOLL-UPDATED-TS            PIC X(26).
           05  HOLL-INSURED-NAME          PIC X(60).
           05  HOLL-STATUS-CODE           PIC X(3).
           05  HOLL-CARGO-CLASS           PIC X(4).
           05  HOLL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLL-CANCELLED-FLAG        PIC X.
           05  HOLL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLL-FILLER          PIC X(39).
