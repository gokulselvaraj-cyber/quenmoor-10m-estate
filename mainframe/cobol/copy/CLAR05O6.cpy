      * ==================================================================
      * COPYBOOK : CLAR05O6 - APAC1REINSURANCE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR05O6.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAUSE-NO             PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(12).
           05  CLAR-UPDATED-TS            PIC X(26).
           05  CLAR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAR-QUANTITY              PIC S9(9) COMP.
           05  CLAR-LIEN-FLAG             PIC X.
           05  CLAR-CARGO-CLASS           PIC X(4).
           05  CLAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAR-CONTACT-EMAIL         PIC X(80).
           05  CLAR-FILLER          PIC X(22).
