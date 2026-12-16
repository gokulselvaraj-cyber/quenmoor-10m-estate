      * ==================================================================
      * COPYBOOK : AUDF07WK - GULF1FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF07WK.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(12).
           05  AUDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDF-CREATED-TS            PIC X(26).
           05  AUDF-PERIL-CODE            PIC X(4).
           05  AUDF-PRIORITY              PIC S9(9) COMP.
           05  AUDF-CANCELLED-FLAG        PIC X.
           05  AUDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDF-UPDATED-TS            PIC X(26).
           05  AUDF-TREATY-REF            PIC X(12).
           05  AUDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDF-FILLER          PIC X(36).
