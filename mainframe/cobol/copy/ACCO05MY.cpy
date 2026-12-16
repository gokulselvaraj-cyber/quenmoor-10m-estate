      * ==================================================================
      * COPYBOOK : ACCO05MY - APAC1OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO05MY.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(12).
           05  ACCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCO-APPROVED-FLAG         PIC X.
           05  ACCO-COUNTRY-CODE          PIC X(2).
           05  ACCO-CARGO-CLASS           PIC X(4).
           05  ACCO-UPDATED-TS            PIC X(26).
           05  ACCO-CREATED-BY            PIC X(12).
           05  ACCO-QUANTITY              PIC S9(9) COMP.
           05  ACCO-SURVEYOR-REF          PIC X(12).
           05  ACCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCO-BROKER-REF            PIC X(14).
           05  ACCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCO-FILLER          PIC X(26).
