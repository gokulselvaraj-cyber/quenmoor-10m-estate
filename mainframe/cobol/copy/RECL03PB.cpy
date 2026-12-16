      * ==================================================================
      * COPYBOOK : RECL03PB - GULF LIABILITY RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL03PB.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECONCILIATION-NO     PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(10).
           05  RECL-CREATED-BY            PIC X(12).
           05  RECL-CURRENCY-CODE         PIC X(3).
           05  RECL-SURVEYOR-REF          PIC X(12).
           05  RECL-CARGO-CLASS           PIC X(4).
           05  RECL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-PERIL-CODE            PIC X(4).
           05  RECL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECL-QUANTITY              PIC S9(9) COMP.
           05  RECL-UPDATED-TS            PIC X(26).
           05  RECL-FILLER          PIC X(39).
