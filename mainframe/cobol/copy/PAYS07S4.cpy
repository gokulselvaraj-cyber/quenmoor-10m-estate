      * ==================================================================
      * COPYBOOK : PAYS07S4 - GULF1STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS07S4.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(12).
           05  PAYS-CARGO-CLASS           PIC X(4).
           05  PAYS-UPDATED-TS            PIC X(26).
           05  PAYS-CREATED-TS            PIC X(26).
           05  PAYS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYS-PERIL-CODE            PIC X(4).
           05  PAYS-TREATY-REF            PIC X(12).
           05  PAYS-CANCELLED-FLAG        PIC X.
           05  PAYS-STATUS-CODE           PIC X(3).
           05  PAYS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYS-APPROVED-FLAG         PIC X.
           05  PAYS-FILLER          PIC X(20).
