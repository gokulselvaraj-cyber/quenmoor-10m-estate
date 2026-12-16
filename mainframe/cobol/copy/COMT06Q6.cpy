      * ==================================================================
      * COPYBOOK : COMT06Q6 - NORDIC1TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT06Q6.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(12).
           05  COMT-QUANTITY              PIC S9(9) COMP.
           05  COMT-CREATED-TS            PIC X(26).
           05  COMT-PERIL-CODE            PIC X(4).
           05  COMT-CARGO-CLASS           PIC X(4).
           05  COMT-PRIORITY              PIC S9(9) COMP.
           05  COMT-SURVEYOR-REF          PIC X(12).
           05  COMT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMT-FILLER          PIC X(22).
