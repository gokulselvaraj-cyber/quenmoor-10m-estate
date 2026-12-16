      * ==================================================================
      * COPYBOOK : STAC05QL - APAC1CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC05QL.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(10).
           05  STAC-PERIL-CODE            PIC X(4).
           05  STAC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAC-SURVEYOR-REF          PIC X(12).
           05  STAC-CREATED-TS            PIC X(26).
           05  STAC-APPROVED-FLAG         PIC X.
           05  STAC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAC-LIEN-FLAG             PIC X.
           05  STAC-FILLER          PIC X(37).
