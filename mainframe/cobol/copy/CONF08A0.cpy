      * ==================================================================
      * COPYBOOK : CONF08A0 - GULF1FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF08A0.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONF-CARGO-CLASS           PIC X(4).
           05  CONF-REMARKS               PIC X(120).
           05  CONF-EXPIRY-DATE           PIC 9(8).
           05  CONF-EXPIRY-DATE-R REDEFINES CONF-EXPIRY-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONF-TREATY-REF            PIC X(12).
           05  CONF-FILLER          PIC X(16).
