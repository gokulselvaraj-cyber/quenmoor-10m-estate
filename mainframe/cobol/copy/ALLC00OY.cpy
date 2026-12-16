      * ==================================================================
      * COPYBOOK : ALLC00OY - EMEA CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC00OY.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(16).
           05  ALLC-STATUS-CODE           PIC X(3).
           05  ALLC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLC-BROKER-REF            PIC X(14).
           05  ALLC-SURVEYOR-REF          PIC X(12).
           05  ALLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLC-FILLER          PIC X(26).
