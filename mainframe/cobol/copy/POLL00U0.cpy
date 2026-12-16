      * ==================================================================
      * COPYBOOK : POLL00U0 - EMEA LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL00U0.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(16).
           05  POLL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLL-EFFECTIVE-DATE        PIC 9(8).
           05  POLL-EFFECTIVE-DATE-R REDEFINES POLL-EFFECTIVE-DATE.
               10  POLL-YYYY  PIC 9(4).
               10  POLL-MM    PIC 99.
               10  POLL-DD    PIC 99.
           05  POLL-BROKER-REF            PIC X(14).
           05  POLL-CONTACT-EMAIL         PIC X(80).
           05  POLL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLL-SURVEYOR-REF          PIC X(12).
           05  POLL-CREATED-TS            PIC X(26).
           05  POLL-UPDATED-TS            PIC X(26).
           05  POLL-CANCELLED-FLAG        PIC X.
           05  POLL-STATUS-CODE           PIC X(3).
           05  POLL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLL-CURRENCY-CODE         PIC X(3).
           05  POLL-FILLER          PIC X(16).
