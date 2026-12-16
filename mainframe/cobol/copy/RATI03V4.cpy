      * ==================================================================
      * COPYBOOK : RATI03V4 - GULF INLAND RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATI03V4.
           05  RATI-REC-TYPE        PIC X(2).
           05  RATI-RATE-NO               PIC X(12).
           05  RATI-INLAND-REF            PIC X(12).
           05  RATI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATI-QUANTITY              PIC S9(9) COMP.
           05  RATI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATI-TREATY-REF            PIC X(12).
           05  RATI-CARGO-CLASS           PIC X(4).
           05  RATI-CREATED-TS            PIC X(26).
           05  RATI-LIEN-FLAG             PIC X.
           05  RATI-FILLER          PIC X(32).
