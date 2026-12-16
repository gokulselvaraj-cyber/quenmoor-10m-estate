      * ==================================================================
      * COPYBOOK : CERB01LB - APAC BROKER CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERB01LB.
           05  CERB-REC-TYPE        PIC X(2).
           05  CERB-CERTIFICATE-NO        PIC X(12).
           05  CERB-BROKER-REF            PIC X(16).
           05  CERB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERB-CREATED-BY            PIC X(12).
           05  CERB-QUANTITY              PIC S9(9) COMP.
           05  CERB-COUNTRY-CODE          PIC X(2).
           05  CERB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERB-REMARKS               PIC X(120).
           05  CERB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERB-CANCELLED-FLAG        PIC X.
           05  CERB-FILLER          PIC X(39).
