      * ==================================================================
      * COPYBOOK : ACCT010A - EMEA TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT010A.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(10).
           05  ACCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCT-BROKER-REF            PIC X(14).
           05  ACCT-CURRENCY-CODE         PIC X(3).
           05  ACCT-STATUS-CODE           PIC X(3).
           05  ACCT-QUANTITY              PIC S9(9) COMP.
           05  ACCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCT-PERIL-CODE            PIC X(4).
           05  ACCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCT-LIEN-FLAG             PIC X.
           05  ACCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCT-FILLER          PIC X(26).
