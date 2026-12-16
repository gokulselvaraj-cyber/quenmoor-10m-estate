      * ==================================================================
      * COPYBOOK : DOCT05WC - APAC1TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT05WC.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(16).
           05  DOCT-PRIORITY              PIC S9(9) COMP.
           05  DOCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCT-CANCELLED-FLAG        PIC X.
           05  DOCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCT-BROKER-REF            PIC X(14).
           05  DOCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCT-CURRENCY-CODE         PIC X(3).
           05  DOCT-CREATED-BY            PIC X(12).
           05  DOCT-FILLER          PIC X(28).
