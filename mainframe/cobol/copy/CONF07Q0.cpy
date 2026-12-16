      * ==================================================================
      * COPYBOOK : CONF07Q0 - IBERIA1FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF07Q0.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(16).
           05  CONF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONF-SETTLEMENT-DATE       PIC 9(8).
           05  CONF-SETTLEMENT-DATE-R REDEFINES CONF-SETTLEMENT-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-CREATED-TS            PIC X(26).
           05  CONF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONF-APPROVED-FLAG         PIC X.
           05  CONF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONF-REMARKS               PIC X(120).
           05  CONF-FILLER          PIC X(16).
