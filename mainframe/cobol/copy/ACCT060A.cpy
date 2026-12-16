      * ==================================================================
      * COPYBOOK : ACCT060A - APAC1TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT060A.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(10).
           05  ACCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCT-UPDATED-TS            PIC X(26).
           05  ACCT-PORT-OF-LOADING       PIC X(5).
           05  ACCT-CREATED-TS            PIC X(26).
           05  ACCT-LIEN-FLAG             PIC X.
           05  ACCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCT-FILLER          PIC X(26).
