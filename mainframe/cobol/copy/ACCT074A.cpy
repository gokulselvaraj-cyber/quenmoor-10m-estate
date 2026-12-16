      * ==================================================================
      * COPYBOOK : ACCT074A - NORDIC1TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT074A.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(12).
           05  ACCT-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCT-BROKER-REF            PIC X(14).
           05  ACCT-LINE-COUNT            PIC S9(9) COMP.
           05  ACCT-CANCELLED-FLAG        PIC X.
           05  ACCT-QUANTITY              PIC S9(9) COMP.
           05  ACCT-PORT-OF-LOADING       PIC X(5).
           05  ACCT-CARGO-CLASS           PIC X(4).
           05  ACCT-FILLER          PIC X(26).
