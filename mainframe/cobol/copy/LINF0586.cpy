      * ==================================================================
      * COPYBOOK : LINF0586 - EMEA1FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF0586.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(12).
           05  LINF-REMARKS               PIC X(120).
           05  LINF-UPDATED-TS            PIC X(26).
           05  LINF-COUNTRY-CODE          PIC X(2).
           05  LINF-PERIL-CODE            PIC X(4).
           05  LINF-APPROVED-FLAG         PIC X.
           05  LINF-PORT-OF-DISCHARGE     PIC X(5).
           05  LINF-CARGO-CLASS           PIC X(4).
           05  LINF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINF-QUANTITY              PIC S9(9) COMP.
           05  LINF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINF-FILLER          PIC X(22).
