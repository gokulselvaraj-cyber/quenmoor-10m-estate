      * ==================================================================
      * COPYBOOK : RECR024N - AMER REINSURANCE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR024N.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECONCILIATION-NO     PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(10).
           05  RECR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-SURVEYOR-REF          PIC X(12).
           05  RECR-CANCELLED-FLAG        PIC X.
           05  RECR-REMARKS               PIC X(120).
           05  RECR-PERIL-CODE            PIC X(4).
           05  RECR-UPDATED-TS            PIC X(26).
           05  RECR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECR-QUANTITY              PIC S9(9) COMP.
           05  RECR-CONTACT-EMAIL         PIC X(80).
           05  RECR-FILLER          PIC X(39).
