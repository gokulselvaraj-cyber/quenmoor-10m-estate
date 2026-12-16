      * ==================================================================
      * COPYBOOK : BORI01E9 - APAC INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI01E9.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(16).
           05  BORI-APPROVED-FLAG         PIC X.
           05  BORI-CARGO-CLASS           PIC X(4).
           05  BORI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORI-CREATED-TS            PIC X(26).
           05  BORI-CREATED-BY            PIC X(12).
           05  BORI-CANCELLED-FLAG        PIC X.
           05  BORI-INSURED-NAME          PIC X(60).
           05  BORI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORI-FILLER          PIC X(25).
