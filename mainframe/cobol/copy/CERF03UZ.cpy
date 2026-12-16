      * ==================================================================
      * COPYBOOK : CERF03UZ - GULF FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF03UZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(10).
           05  CERF-SURVEYOR-REF          PIC X(12).
           05  CERF-CREATED-TS            PIC X(26).
           05  CERF-REMARKS               PIC X(120).
           05  CERF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERF-LIEN-FLAG             PIC X.
           05  CERF-CARGO-CLASS           PIC X(4).
           05  CERF-PRIORITY              PIC S9(9) COMP.
           05  CERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERF-FILLER          PIC X(27).
