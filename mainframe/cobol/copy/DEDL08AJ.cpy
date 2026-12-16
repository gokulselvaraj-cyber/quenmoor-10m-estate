      * ==================================================================
      * COPYBOOK : DEDL08AJ - GULF1LIABILITY DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDL08AJ.
           05  DEDL-REC-TYPE        PIC X(2).
           05  DEDL-DEDUCTIBLE-NO         PIC X(12).
           05  DEDL-LIABILITY-REF         PIC X(12).
           05  DEDL-CARGO-CLASS           PIC X(4).
           05  DEDL-STATUS-CODE           PIC X(3).
           05  DEDL-LIEN-FLAG             PIC X.
           05  DEDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDL-CURRENCY-CODE         PIC X(3).
           05  DEDL-PRIORITY              PIC S9(9) COMP.
           05  DEDL-CANCELLED-FLAG        PIC X.
           05  DEDL-CREATED-TS            PIC X(26).
           05  DEDL-TREATY-REF            PIC X(12).
           05  DEDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDL-FILLER          PIC X(35).
