      * ==================================================================
      * COPYBOOK : STAR04ZX - LEVANT REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR04ZX.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(10).
           05  STAR-CREATED-TS            PIC X(26).
           05  STAR-REMARKS               PIC X(120).
           05  STAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAR-PORT-OF-LOADING       PIC X(5).
           05  STAR-CONTACT-EMAIL         PIC X(80).
           05  STAR-CANCELLED-FLAG        PIC X.
           05  STAR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAR-FILLER          PIC X(37).
