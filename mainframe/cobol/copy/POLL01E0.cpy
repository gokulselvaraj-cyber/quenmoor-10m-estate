      * ==================================================================
      * COPYBOOK : POLL01E0 - APAC LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL01E0.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(12).
           05  POLL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLL-UPDATED-TS            PIC X(26).
           05  POLL-SETTLEMENT-DATE       PIC 9(8).
           05  POLL-SETTLEMENT-DATE-R REDEFINES POLL-SETTLEMENT-DATE.
               10  POLL-YYYY  PIC 9(4).
               10  POLL-MM    PIC 99.
               10  POLL-DD    PIC 99.
           05  POLL-PORT-OF-DISCHARGE     PIC X(5).
           05  POLL-CREATED-TS            PIC X(26).
           05  POLL-CREATED-BY            PIC X(12).
           05  POLL-CONTACT-EMAIL         PIC X(80).
           05  POLL-REMARKS               PIC X(120).
           05  POLL-LIEN-FLAG             PIC X.
           05  POLL-PRIORITY              PIC S9(9) COMP.
           05  POLL-FILLER          PIC X(16).
