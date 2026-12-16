      * ==================================================================
      * COPYBOOK : CERP05AN - EMEA1PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP05AN.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(10).
           05  CERP-COUNTRY-CODE          PIC X(2).
           05  CERP-CONTACT-EMAIL         PIC X(80).
           05  CERP-VESSEL-NAME           PIC X(40).
           05  CERP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERP-UPDATED-TS            PIC X(26).
           05  CERP-CREATED-TS            PIC X(26).
           05  CERP-STATUS-CODE           PIC X(3).
           05  CERP-PERIL-CODE            PIC X(4).
           05  CERP-CARGO-CLASS           PIC X(4).
           05  CERP-FILLER          PIC X(39).
