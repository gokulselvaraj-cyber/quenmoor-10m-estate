      * ==================================================================
      * COPYBOOK : POLO062C - APAC1OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO062C.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(16).
           05  POLO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLO-VOYAGE-REF            PIC X(16).
           05  POLO-STATUS-CODE           PIC X(3).
           05  POLO-CURRENCY-CODE         PIC X(3).
           05  POLO-QUANTITY              PIC S9(9) COMP.
           05  POLO-CARGO-CLASS           PIC X(4).
           05  POLO-BROKER-REF            PIC X(14).
           05  POLO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLO-CREATED-TS            PIC X(26).
           05  POLO-FILLER          PIC X(28).
