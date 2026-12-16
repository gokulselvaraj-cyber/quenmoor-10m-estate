      * ==================================================================
      * COPYBOOK : INSC01IG - APAC CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC01IG.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(12).
           05  INSC-CURRENCY-CODE         PIC X(3).
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-COUNTRY-CODE          PIC X(2).
           05  INSC-QUANTITY              PIC S9(9) COMP.
           05  INSC-INSURED-NAME          PIC X(60).
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-FILLER          PIC X(32).
