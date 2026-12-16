      * ==================================================================
      * COPYBOOK : REFC059J - EMEA1CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC059J.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(10).
           05  REFC-STATUS-CODE           PIC X(3).
           05  REFC-UPDATED-TS            PIC X(26).
           05  REFC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFC-PORT-OF-LOADING       PIC X(5).
           05  REFC-VOYAGE-REF            PIC X(16).
           05  REFC-PRIORITY              PIC S9(9) COMP.
           05  REFC-FILLER          PIC X(23).
