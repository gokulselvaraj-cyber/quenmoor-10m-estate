      * ==================================================================
      * COPYBOOK : POLL07I0 - IBERIA1LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL07I0.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(12).
           05  POLL-LINE-COUNT            PIC S9(9) COMP.
           05  POLL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLL-CURRENCY-CODE         PIC X(3).
           05  POLL-CANCELLED-FLAG        PIC X.
           05  POLL-PRIORITY              PIC S9(9) COMP.
           05  POLL-CREATED-BY            PIC X(12).
           05  POLL-CONTACT-EMAIL         PIC X(80).
           05  POLL-FILLER          PIC X(16).
