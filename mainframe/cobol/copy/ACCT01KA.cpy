      * ==================================================================
      * COPYBOOK : ACCT01KA - APAC TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT01KA.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(16).
           05  ACCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCT-COUNTRY-CODE          PIC X(2).
           05  ACCT-UPDATED-TS            PIC X(26).
           05  ACCT-PRIORITY              PIC S9(9) COMP.
           05  ACCT-CANCELLED-FLAG        PIC X.
           05  ACCT-QUANTITY              PIC S9(9) COMP.
           05  ACCT-VESSEL-NAME           PIC X(40).
           05  ACCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCT-FILLER          PIC X(26).
