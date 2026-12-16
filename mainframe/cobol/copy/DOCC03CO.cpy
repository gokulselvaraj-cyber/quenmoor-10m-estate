      * ==================================================================
      * COPYBOOK : DOCC03CO - GULF CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC03CO.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(10).
           05  DOCC-CURRENCY-CODE         PIC X(3).
           05  DOCC-INSURED-NAME          PIC X(60).
           05  DOCC-QUANTITY              PIC S9(9) COMP.
           05  DOCC-CREATED-TS            PIC X(26).
           05  DOCC-UPDATED-TS            PIC X(26).
           05  DOCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCC-STATUS-CODE           PIC X(3).
           05  DOCC-CREATED-BY            PIC X(12).
           05  DOCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-FILLER          PIC X(16).
