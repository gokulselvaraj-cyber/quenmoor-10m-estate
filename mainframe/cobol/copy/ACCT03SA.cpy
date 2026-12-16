      * ==================================================================
      * COPYBOOK : ACCT03SA - GULF TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT03SA.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(12).
           05  ACCT-PORT-OF-LOADING       PIC X(5).
           05  ACCT-SURVEYOR-REF          PIC X(12).
           05  ACCT-CANCELLED-FLAG        PIC X.
           05  ACCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCT-QUANTITY              PIC S9(9) COMP.
           05  ACCT-REMARKS               PIC X(120).
           05  ACCT-VOYAGE-REF            PIC X(16).
           05  ACCT-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCT-CONTACT-EMAIL         PIC X(80).
           05  ACCT-INSURED-NAME          PIC X(60).
           05  ACCT-FILLER          PIC X(26).
