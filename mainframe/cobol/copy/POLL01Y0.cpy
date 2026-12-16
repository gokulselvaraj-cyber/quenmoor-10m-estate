      * ==================================================================
      * COPYBOOK : POLL01Y0 - AMER LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL01Y0.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(12).
           05  POLL-INSURED-NAME          PIC X(60).
           05  POLL-CARGO-CLASS           PIC X(4).
           05  POLL-REMARKS               PIC X(120).
           05  POLL-CURRENCY-CODE         PIC X(3).
           05  POLL-TREATY-REF            PIC X(12).
           05  POLL-STATUS-CODE           PIC X(3).
           05  POLL-CONTACT-EMAIL         PIC X(80).
           05  POLL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLL-LIEN-FLAG             PIC X.
           05  POLL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLL-SETTLEMENT-DATE       PIC 9(8).
           05  POLL-SETTLEMENT-DATE-R REDEFINES POLL-SETTLEMENT-DATE.
               10  POLL-YYYY  PIC 9(4).
               10  POLL-MM    PIC 99.
               10  POLL-DD    PIC 99.
           05  POLL-FILLER          PIC X(16).
