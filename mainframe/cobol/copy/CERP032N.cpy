      * ==================================================================
      * COPYBOOK : CERP032N - IBERIA PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP032N.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(12).
           05  CERP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERP-CARGO-CLASS           PIC X(4).
           05  CERP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERP-CANCELLED-FLAG        PIC X.
           05  CERP-INSURED-NAME          PIC X(60).
           05  CERP-COUNTRY-CODE          PIC X(2).
           05  CERP-VOYAGE-REF            PIC X(16).
           05  CERP-CONTACT-EMAIL         PIC X(80).
           05  CERP-FILLER          PIC X(39).
