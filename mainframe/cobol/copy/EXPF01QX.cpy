      * ==================================================================
      * COPYBOOK : EXPF01QX - AMER FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF01QX.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(12).
           05  EXPF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPF-PERIL-CODE            PIC X(4).
           05  EXPF-LIEN-FLAG             PIC X.
           05  EXPF-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPF-QUANTITY              PIC S9(9) COMP.
           05  EXPF-UPDATED-TS            PIC X(26).
           05  EXPF-REMARKS               PIC X(120).
           05  EXPF-APPROVED-FLAG         PIC X.
           05  EXPF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPF-CARGO-CLASS           PIC X(4).
           05  EXPF-FILLER          PIC X(25).
