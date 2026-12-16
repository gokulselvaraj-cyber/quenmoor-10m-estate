      * ==================================================================
      * COPYBOOK : CARC05RK - APAC1CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC05RK.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(12).
           05  CARC-BROKER-REF            PIC X(14).
           05  CARC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARC-REMARKS               PIC X(120).
           05  CARC-INSURED-NAME          PIC X(60).
           05  CARC-LIEN-FLAG             PIC X.
           05  CARC-CURRENCY-CODE         PIC X(3).
           05  CARC-CREATED-BY            PIC X(12).
           05  CARC-PORT-OF-LOADING       PIC X(5).
           05  CARC-VESSEL-NAME           PIC X(40).
           05  CARC-APPROVED-FLAG         PIC X.
           05  CARC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARC-FILLER          PIC X(24).
