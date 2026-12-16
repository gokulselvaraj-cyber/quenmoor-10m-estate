      * ==================================================================
      * COPYBOOK : ENDR0555 - EMEA1REINSURANCE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDR0555.
           05  ENDR-REC-TYPE        PIC X(2).
           05  ENDR-ENDORSEMENT-NO        PIC X(12).
           05  ENDR-REINSURANCE-REF       PIC X(10).
           05  ENDR-CONTACT-EMAIL         PIC X(80).
           05  ENDR-BROKER-REF            PIC X(14).
           05  ENDR-INSURED-NAME          PIC X(60).
           05  ENDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDR-PRIORITY              PIC S9(9) COMP.
           05  ENDR-REMARKS               PIC X(120).
           05  ENDR-UPDATED-TS            PIC X(26).
           05  ENDR-PERIL-CODE            PIC X(4).
           05  ENDR-CREATED-TS            PIC X(26).
           05  ENDR-QUANTITY              PIC S9(9) COMP.
           05  ENDR-CARGO-CLASS           PIC X(4).
           05  ENDR-FILLER          PIC X(33).
