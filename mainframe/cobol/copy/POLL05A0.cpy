      * ==================================================================
      * COPYBOOK : POLL05A0 - EMEA1LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL05A0.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(10).
           05  POLL-VESSEL-NAME           PIC X(40).
           05  POLL-PORT-OF-LOADING       PIC X(5).
           05  POLL-TREATY-REF            PIC X(12).
           05  POLL-CREATED-BY            PIC X(12).
           05  POLL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLL-BROKER-REF            PIC X(14).
           05  POLL-STATUS-CODE           PIC X(3).
           05  POLL-FILLER          PIC X(16).
