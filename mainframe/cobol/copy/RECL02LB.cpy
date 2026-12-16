      * ==================================================================
      * COPYBOOK : RECL02LB - NORDIC LIABILITY RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL02LB.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECONCILIATION-NO     PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-COUNTRY-CODE          PIC X(2).
           05  RECL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECL-CREATED-BY            PIC X(12).
           05  RECL-BROKER-REF            PIC X(14).
           05  RECL-CURRENCY-CODE         PIC X(3).
           05  RECL-TREATY-REF            PIC X(12).
           05  RECL-CARGO-CLASS           PIC X(4).
           05  RECL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECL-CREATED-TS            PIC X(26).
           05  RECL-FILLER          PIC X(39).
