      * ==================================================================
      * COPYBOOK : ALLC05OY - APAC1CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC05OY.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(10).
           05  ALLC-APPROVED-FLAG         PIC X.
           05  ALLC-UPDATED-TS            PIC X(26).
           05  ALLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLC-INSURED-NAME          PIC X(60).
           05  ALLC-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLC-COUNTRY-CODE          PIC X(2).
           05  ALLC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLC-PRIORITY              PIC S9(9) COMP.
           05  ALLC-BROKER-REF            PIC X(14).
           05  ALLC-CREATED-BY            PIC X(12).
           05  ALLC-FILLER          PIC X(26).
