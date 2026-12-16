      * ==================================================================
      * COPYBOOK : ACCT06KA - AMER1TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT06KA.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(16).
           05  ACCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCT-CREATED-TS            PIC X(26).
           05  ACCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCT-APPROVED-FLAG         PIC X.
           05  ACCT-CURRENCY-CODE         PIC X(3).
           05  ACCT-EFFECTIVE-DATE        PIC 9(8).
           05  ACCT-EFFECTIVE-DATE-R REDEFINES ACCT-EFFECTIVE-DATE.
               10  ACCT-YYYY  PIC 9(4).
               10  ACCT-MM    PIC 99.
               10  ACCT-DD    PIC 99.
           05  ACCT-CARGO-CLASS           PIC X(4).
           05  ACCT-PORT-OF-LOADING       PIC X(5).
           05  ACCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCT-PERIL-CODE            PIC X(4).
           05  ACCT-FILLER          PIC X(26).
