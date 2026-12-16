      * ==================================================================
      * COPYBOOK : ACCT07OA - IBERIA1TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT07OA.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(16).
           05  ACCT-COUNTRY-CODE          PIC X(2).
           05  ACCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCT-LIEN-FLAG             PIC X.
           05  ACCT-SURVEYOR-REF          PIC X(12).
           05  ACCT-CREATED-BY            PIC X(12).
           05  ACCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCT-QUANTITY              PIC S9(9) COMP.
           05  ACCT-CREATED-TS            PIC X(26).
           05  ACCT-CARGO-CLASS           PIC X(4).
           05  ACCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCT-FILLER          PIC X(26).
