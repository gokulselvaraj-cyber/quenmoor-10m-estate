      * ==================================================================
      * COPYBOOK : CERH01RZ - AMER HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH01RZ.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(16).
           05  CERH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERH-CARGO-CLASS           PIC X(4).
           05  CERH-QUANTITY              PIC S9(9) COMP.
           05  CERH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERH-PERIL-CODE            PIC X(4).
           05  CERH-LINE-COUNT            PIC S9(9) COMP.
           05  CERH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERH-CANCELLED-FLAG        PIC X.
           05  CERH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERH-INSURED-NAME          PIC X(60).
           05  CERH-FILLER          PIC X(39).
