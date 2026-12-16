      * ==================================================================
      * COPYBOOK : POLL03M0 - GULF LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL03M0.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(10).
           05  POLL-CARGO-CLASS           PIC X(4).
           05  POLL-CONTACT-EMAIL         PIC X(80).
           05  POLL-TREATY-REF            PIC X(12).
           05  POLL-QUANTITY              PIC S9(9) COMP.
           05  POLL-BROKER-REF            PIC X(14).
           05  POLL-SURVEYOR-REF          PIC X(12).
           05  POLL-VOYAGE-REF            PIC X(16).
           05  POLL-APPROVED-FLAG         PIC X.
           05  POLL-VESSEL-NAME           PIC X(40).
           05  POLL-CREATED-TS            PIC X(26).
           05  POLL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLL-LIEN-FLAG             PIC X.
           05  POLL-FILLER          PIC X(16).
