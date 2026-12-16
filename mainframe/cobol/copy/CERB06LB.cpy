      * ==================================================================
      * COPYBOOK : CERB06LB - AMER1BROKER CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERB06LB.
           05  CERB-REC-TYPE        PIC X(2).
           05  CERB-CERTIFICATE-NO        PIC X(12).
           05  CERB-BROKER-REF            PIC X(16).
           05  CERB-CARGO-CLASS           PIC X(4).
           05  CERB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERB-STATUS-CODE           PIC X(3).
           05  CERB-CANCELLED-FLAG        PIC X.
           05  CERB-PORT-OF-LOADING       PIC X(5).
           05  CERB-CREATED-BY            PIC X(12).
           05  CERB-PERIL-CODE            PIC X(4).
           05  CERB-PRIORITY              PIC S9(9) COMP.
           05  CERB-COUNTRY-CODE          PIC X(2).
           05  CERB-UPDATED-TS            PIC X(26).
           05  CERB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERB-FILLER          PIC X(39).
