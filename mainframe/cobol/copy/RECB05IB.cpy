      * ==================================================================
      * COPYBOOK : RECB05IB - EMEA1BROKER RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB05IB.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECONCILIATION-NO     PIC X(12).
           05  RECB-BROKER-REF            PIC X(16).
           05  RECB-CARGO-CLASS           PIC X(4).
           05  RECB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECB-INSURED-NAME          PIC X(60).
           05  RECB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-EFFECTIVE-DATE        PIC 9(8).
           05  RECB-EFFECTIVE-DATE-R REDEFINES RECB-EFFECTIVE-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-SURVEYOR-REF          PIC X(12).
           05  RECB-REMARKS               PIC X(120).
           05  RECB-CREATED-TS            PIC X(26).
           05  RECB-FILLER          PIC X(27).
