      * ==================================================================
      * COPYBOOK : DOCT06GC - AMER1TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT06GC.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(16).
           05  DOCT-APPROVED-FLAG         PIC X.
           05  DOCT-CARGO-CLASS           PIC X(4).
           05  DOCT-CURRENCY-CODE         PIC X(3).
           05  DOCT-COUNTRY-CODE          PIC X(2).
           05  DOCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCT-PRIORITY              PIC S9(9) COMP.
           05  DOCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCT-FILLER          PIC X(28).
