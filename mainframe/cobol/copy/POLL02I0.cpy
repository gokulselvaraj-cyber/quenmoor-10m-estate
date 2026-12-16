      * ==================================================================
      * COPYBOOK : POLL02I0 - NORDIC LIABILITY POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLL02I0.
           05  POLL-REC-TYPE        PIC X(2).
           05  POLL-POLICY-NO             PIC X(12).
           05  POLL-LIABILITY-REF         PIC X(10).
           05  POLL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLL-INSURED-NAME          PIC X(60).
           05  POLL-EXPIRY-DATE           PIC 9(8).
           05  POLL-EXPIRY-DATE-R REDEFINES POLL-EXPIRY-DATE.
               10  POLL-YYYY  PIC 9(4).
               10  POLL-MM    PIC 99.
               10  POLL-DD    PIC 99.
           05  POLL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLL-SURVEYOR-REF          PIC X(12).
           05  POLL-VESSEL-NAME           PIC X(40).
           05  POLL-PRIORITY              PIC S9(9) COMP.
           05  POLL-QUANTITY              PIC S9(9) COMP.
           05  POLL-CONTACT-EMAIL         PIC X(80).
           05  POLL-STATUS-CODE           PIC X(3).
           05  POLL-FILLER          PIC X(16).
