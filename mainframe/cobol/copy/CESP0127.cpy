      * ==================================================================
      * COPYBOOK : CESP0127 - EMEA PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP0127.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(16).
           05  CESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESP-PORT-OF-LOADING       PIC X(5).
           05  CESP-COUNTRY-CODE          PIC X(2).
           05  CESP-CREATED-BY            PIC X(12).
           05  CESP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESP-PERIL-CODE            PIC X(4).
           05  CESP-CARGO-CLASS           PIC X(4).
           05  CESP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESP-BROKER-REF            PIC X(14).
           05  CESP-PORT-OF-DISCHARGE     PIC X(5).
           05  CESP-TREATY-REF            PIC X(12).
           05  CESP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESP-FILLER          PIC X(23).
