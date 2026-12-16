      * ==================================================================
      * COPYBOOK : BINI06NS - AMER1INLAND BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINI06NS.
           05  BINI-REC-TYPE        PIC X(2).
           05  BINI-BINDER-NO             PIC X(12).
           05  BINI-INLAND-REF            PIC X(16).
           05  BINI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINI-CARGO-CLASS           PIC X(4).
           05  BINI-SURVEYOR-REF          PIC X(12).
           05  BINI-APPROVED-FLAG         PIC X.
           05  BINI-STATUS-CODE           PIC X(3).
           05  BINI-CREATED-TS            PIC X(26).
           05  BINI-REMARKS               PIC X(120).
           05  BINI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINI-FILLER          PIC X(32).
