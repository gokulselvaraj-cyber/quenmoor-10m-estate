      * ==================================================================
      * COPYBOOK : CERP046N - BALTIC PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP046N.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(16).
           05  CERP-SURVEYOR-REF          PIC X(12).
           05  CERP-CREATED-TS            PIC X(26).
           05  CERP-UPDATED-TS            PIC X(26).
           05  CERP-PORT-OF-DISCHARGE     PIC X(5).
           05  CERP-CANCELLED-FLAG        PIC X.
           05  CERP-CONTACT-EMAIL         PIC X(80).
           05  CERP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERP-QUANTITY              PIC S9(9) COMP.
           05  CERP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERP-APPROVED-FLAG         PIC X.
           05  CERP-REMARKS               PIC X(120).
           05  CERP-FILLER          PIC X(39).
