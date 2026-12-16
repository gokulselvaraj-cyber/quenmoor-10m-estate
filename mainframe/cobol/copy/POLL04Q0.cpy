      * ==================================================================
      * COPYBOOK : POLL04Q0 - LEVANT LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL04Q0.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(10).
           05  POLL-PRIORITY              PIC S9(9) COMP.
           05  POLL-UPDATED-TS            PIC X(26).
           05  POLL-CARGO-CLASS           PIC X(4).
           05  POLL-CANCELLED-FLAG        PIC X.
           05  POLL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLL-COUNTRY-CODE          PIC X(2).
           05  POLL-STATUS-CODE           PIC X(3).
           05  POLL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLL-QUANTITY              PIC S9(9) COMP.
           05  POLL-APPROVED-FLAG         PIC X.
           05  POLL-LINE-COUNT            PIC S9(9) COMP.
           05  POLL-FILLER          PIC X(16).
