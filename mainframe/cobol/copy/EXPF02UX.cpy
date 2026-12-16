      * ==================================================================
      * COPYBOOK : EXPF02UX - IBERIA FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF02UX.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(16).
           05  EXPF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPF-SURVEYOR-REF          PIC X(12).
           05  EXPF-REMARKS               PIC X(120).
           05  EXPF-CANCELLED-FLAG        PIC X.
           05  EXPF-PERIL-CODE            PIC X(4).
           05  EXPF-BROKER-REF            PIC X(14).
           05  EXPF-PORT-OF-LOADING       PIC X(5).
           05  EXPF-CREATED-TS            PIC X(26).
           05  EXPF-FILLER          PIC X(25).
