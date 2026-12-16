      * ==================================================================
      * COPYBOOK : POLL0320 - IBERIA LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL0320.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(12).
           05  POLL-QUANTITY              PIC S9(9) COMP.
           05  POLL-CREATED-TS            PIC X(26).
           05  POLL-SURVEYOR-REF          PIC X(12).
           05  POLL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLL-TREATY-REF            PIC X(12).
           05  POLL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLL-LINE-COUNT            PIC S9(9) COMP.
           05  POLL-VOYAGE-REF            PIC X(16).
           05  POLL-PORT-OF-DISCHARGE     PIC X(5).
           05  POLL-CREATED-BY            PIC X(12).
           05  POLL-FILLER          PIC X(16).
