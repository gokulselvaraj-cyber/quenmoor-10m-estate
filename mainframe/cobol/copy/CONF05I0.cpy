      * ==================================================================
      * COPYBOOK : CONF05I0 - EMEA1FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF05I0.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-PRIORITY              PIC S9(9) COMP.
           05  CONF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONF-CREATED-BY            PIC X(12).
           05  CONF-INSURED-NAME          PIC X(60).
           05  CONF-APPROVED-FLAG         PIC X.
           05  CONF-SURVEYOR-REF          PIC X(12).
           05  CONF-QUANTITY              PIC S9(9) COMP.
           05  CONF-FILLER          PIC X(16).
