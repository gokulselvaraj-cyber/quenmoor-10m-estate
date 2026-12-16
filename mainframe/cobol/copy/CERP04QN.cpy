      * ==================================================================
      * COPYBOOK : CERP04QN - LEVANT PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP04QN.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(12).
           05  CERP-VOYAGE-REF            PIC X(16).
           05  CERP-TREATY-REF            PIC X(12).
           05  CERP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERP-COUNTRY-CODE          PIC X(2).
           05  CERP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERP-BROKER-REF            PIC X(14).
           05  CERP-CURRENCY-CODE         PIC X(3).
           05  CERP-INSURED-NAME          PIC X(60).
           05  CERP-CARGO-CLASS           PIC X(4).
           05  CERP-FILLER          PIC X(39).
