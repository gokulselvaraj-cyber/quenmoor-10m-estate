      * ==================================================================
      * COPYBOOK : DOCC050O - EMEA1CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC050O.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(16).
           05  DOCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCC-UPDATED-TS            PIC X(26).
           05  DOCC-INSURED-NAME          PIC X(60).
           05  DOCC-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCC-PRIORITY              PIC S9(9) COMP.
           05  DOCC-COUNTRY-CODE          PIC X(2).
           05  DOCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCC-CARGO-CLASS           PIC X(4).
           05  DOCC-BROKER-REF            PIC X(14).
           05  DOCC-FILLER          PIC X(16).
