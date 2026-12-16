      * ==================================================================
      * COPYBOOK : EXPF052X - EMEA1FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF052X.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(12).
           05  EXPF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPF-CREATED-TS            PIC X(26).
           05  EXPF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPF-CURRENCY-CODE         PIC X(3).
           05  EXPF-REMARKS               PIC X(120).
           05  EXPF-INSURED-NAME          PIC X(60).
           05  EXPF-STATUS-CODE           PIC X(3).
           05  EXPF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPF-CARGO-CLASS           PIC X(4).
           05  EXPF-LINE-COUNT            PIC S9(9) COMP.
           05  EXPF-APPROVED-FLAG         PIC X.
           05  EXPF-FILLER          PIC X(25).
