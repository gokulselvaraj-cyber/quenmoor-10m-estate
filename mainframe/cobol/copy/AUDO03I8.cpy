      * ==================================================================
      * COPYBOOK : AUDO03I8 - GULF OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO03I8.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(10).
           05  AUDO-APPROVED-FLAG         PIC X.
           05  AUDO-CREATED-TS            PIC X(26).
           05  AUDO-CREATED-BY            PIC X(12).
           05  AUDO-CARGO-CLASS           PIC X(4).
           05  AUDO-BROKER-REF            PIC X(14).
           05  AUDO-LIEN-FLAG             PIC X.
           05  AUDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDO-VESSEL-NAME           PIC X(40).
           05  AUDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDO-FILLER          PIC X(24).
