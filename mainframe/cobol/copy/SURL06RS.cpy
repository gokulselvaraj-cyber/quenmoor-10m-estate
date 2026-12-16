      * ==================================================================
      * COPYBOOK : SURL06RS - NORDIC1LIABILITY SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURL06RS.
           05  SURL-REC-TYPE        PIC X(2).
           05  SURL-SURVEYOR-NO           PIC X(12).
           05  SURL-LIABILITY-REF         PIC X(10).
           05  SURL-BROKER-REF            PIC X(14).
           05  SURL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURL-REMARKS               PIC X(120).
           05  SURL-STATUS-CODE           PIC X(3).
           05  SURL-CREATED-TS            PIC X(26).
           05  SURL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURL-CREATED-BY            PIC X(12).
           05  SURL-CARGO-CLASS           PIC X(4).
           05  SURL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURL-FILLER          PIC X(32).
