      * ==================================================================
      * COPYBOOK : PAYC01HG - APAC CARGO PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYC01HG.
           05  PAYC-REC-TYPE        PIC X(2).
           05  PAYC-PAYMENT-NO            PIC X(12).
           05  PAYC-CARGO-REF             PIC X(16).
           05  PAYC-UPDATED-TS            PIC X(26).
           05  PAYC-QUANTITY              PIC S9(9) COMP.
           05  PAYC-PRIORITY              PIC S9(9) COMP.
           05  PAYC-SURVEYOR-REF          PIC X(12).
           05  PAYC-COUNTRY-CODE          PIC X(2).
           05  PAYC-PORT-OF-LOADING       PIC X(5).
           05  PAYC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYC-INSURED-NAME          PIC X(60).
           05  PAYC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYC-CARGO-CLASS           PIC X(4).
           05  PAYC-FILLER          PIC X(20).
