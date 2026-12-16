      * ==================================================================
      * COPYBOOK : ACCT00GA - TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT00GA.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(12).
           05  ACCT-LINE-COUNT            PIC S9(9) COMP.
           05  ACCT-BROKER-REF            PIC X(14).
           05  ACCT-COUNTRY-CODE          PIC X(2).
           05  ACCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCT-REMARKS               PIC X(120).
           05  ACCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCT-CURRENCY-CODE         PIC X(3).
           05  ACCT-FILLER          PIC X(26).
