      * ==================================================================
      * COPYBOOK : RENL02AT - NORDIC LIABILITY RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENL02AT.
           05  RENL-REC-TYPE        PIC X(2).
           05  RENL-RENEWAL-NO            PIC X(12).
           05  RENL-LIABILITY-REF         PIC X(12).
           05  RENL-BROKER-REF            PIC X(14).
           05  RENL-STATUS-CODE           PIC X(3).
           05  RENL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENL-REMARKS               PIC X(120).
           05  RENL-INSURED-NAME          PIC X(60).
           05  RENL-CARGO-CLASS           PIC X(4).
           05  RENL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENL-FILLER          PIC X(21).
