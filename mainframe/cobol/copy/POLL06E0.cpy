      * ==================================================================
      * COPYBOOK : POLL06E0 - AMER1LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL06E0.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(12).
           05  POLL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLL-LINE-COUNT            PIC S9(9) COMP.
           05  POLL-PERIL-CODE            PIC X(4).
           05  POLL-EFFECTIVE-DATE        PIC 9(8).
           05  POLL-EFFECTIVE-DATE-R REDEFINES POLL-EFFECTIVE-DATE.
               10  POLL-YYYY  PIC 9(4).
               10  POLL-MM    PIC 99.
               10  POLL-DD    PIC 99.
           05  POLL-CONTACT-EMAIL         PIC X(80).
           05  POLL-CREATED-BY            PIC X(12).
           05  POLL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLL-CREATED-TS            PIC X(26).
           05  POLL-STATUS-CODE           PIC X(3).
           05  POLL-FILLER          PIC X(16).
