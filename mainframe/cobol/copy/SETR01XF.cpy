      * ==================================================================
      * COPYBOOK : SETR01XF - AMER REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR01XF.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(12).
           05  SETR-PORT-OF-LOADING       PIC X(5).
           05  SETR-INSURED-NAME          PIC X(60).
           05  SETR-CREATED-BY            PIC X(12).
           05  SETR-CANCELLED-FLAG        PIC X.
           05  SETR-CONTACT-EMAIL         PIC X(80).
           05  SETR-CARGO-CLASS           PIC X(4).
           05  SETR-COUNTRY-CODE          PIC X(2).
           05  SETR-PORT-OF-DISCHARGE     PIC X(5).
           05  SETR-QUANTITY              PIC S9(9) COMP.
           05  SETR-APPROVED-FLAG         PIC X.
           05  SETR-FILLER          PIC X(19).
