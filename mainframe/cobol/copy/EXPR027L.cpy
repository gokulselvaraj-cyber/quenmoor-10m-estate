      * ==================================================================
      * COPYBOOK : EXPR027L - AMER REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR027L.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(16).
           05  EXPR-CREATED-BY            PIC X(12).
           05  EXPR-CARGO-CLASS           PIC X(4).
           05  EXPR-REMARKS               PIC X(120).
           05  EXPR-COUNTRY-CODE          PIC X(2).
           05  EXPR-CONTACT-EMAIL         PIC X(80).
           05  EXPR-VESSEL-NAME           PIC X(40).
           05  EXPR-QUANTITY              PIC S9(9) COMP.
           05  EXPR-LIEN-FLAG             PIC X.
           05  EXPR-CANCELLED-FLAG        PIC X.
           05  EXPR-FILLER          PIC X(25).
