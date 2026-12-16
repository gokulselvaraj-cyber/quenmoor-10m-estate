      * ==================================================================
      * COPYBOOK : SETB00V3 - EMEA BROKER SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETB00V3.
           05  SETB-REC-TYPE        PIC X(2).
           05  SETB-SETTLEMENT-NO         PIC X(12).
           05  SETB-BROKER-REF            PIC X(16).
           05  SETB-CANCELLED-FLAG        PIC X.
           05  SETB-CONTACT-EMAIL         PIC X(80).
           05  SETB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETB-VESSEL-NAME           PIC X(40).
           05  SETB-PRIORITY              PIC S9(9) COMP.
           05  SETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETB-CREATED-BY            PIC X(12).
           05  SETB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETB-CARGO-CLASS           PIC X(4).
           05  SETB-COUNTRY-CODE          PIC X(2).
           05  SETB-REMARKS               PIC X(120).
           05  SETB-FILLER          PIC X(31).
