      * ==================================================================
      * COPYBOOK : ACCT04CA - BALTIC TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT04CA.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(10).
           05  ACCT-SURVEYOR-REF          PIC X(12).
           05  ACCT-QUANTITY              PIC S9(9) COMP.
           05  ACCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCT-PRIORITY              PIC S9(9) COMP.
           05  ACCT-CREATED-TS            PIC X(26).
           05  ACCT-COUNTRY-CODE          PIC X(2).
           05  ACCT-UPDATED-TS            PIC X(26).
           05  ACCT-TREATY-REF            PIC X(12).
           05  ACCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCT-FILLER          PIC X(26).
