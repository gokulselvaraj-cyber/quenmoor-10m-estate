      * ==================================================================
      * COPYBOOK : POLL0820 - GULF1LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL0820.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(10).
           05  POLL-CURRENCY-CODE         PIC X(3).
           05  POLL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLL-EXPIRY-DATE           PIC 9(8).
           05  POLL-EXPIRY-DATE-R REDEFINES POLL-EXPIRY-DATE.
               10  POLL-YYYY  PIC 9(4).
               10  POLL-MM    PIC 99.
               10  POLL-DD    PIC 99.
           05  POLL-BROKER-REF            PIC X(14).
           05  POLL-CONTACT-EMAIL         PIC X(80).
           05  POLL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLL-SURVEYOR-REF          PIC X(12).
           05  POLL-STATUS-CODE           PIC X(3).
           05  POLL-SETTLEMENT-DATE       PIC 9(8).
           05  POLL-SETTLEMENT-DATE-R REDEFINES POLL-SETTLEMENT-DATE.
               10  POLL-YYYY  PIC 9(4).
               10  POLL-MM    PIC 99.
               10  POLL-DD    PIC 99.
           05  POLL-FILLER          PIC X(16).
