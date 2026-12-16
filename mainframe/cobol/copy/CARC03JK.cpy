      * ==================================================================
      * COPYBOOK : CARC03JK - GULF CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC03JK.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(16).
           05  CARC-VOYAGE-REF            PIC X(16).
           05  CARC-REMARKS               PIC X(120).
           05  CARC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARC-APPROVED-FLAG         PIC X.
           05  CARC-CURRENCY-CODE         PIC X(3).
           05  CARC-CONTACT-EMAIL         PIC X(80).
           05  CARC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARC-CREATED-TS            PIC X(26).
           05  CARC-FILLER          PIC X(24).
