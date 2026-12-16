      * ==================================================================
      * COPYBOOK : CONF03A0 - IBERIA FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF03A0.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-CREATED-BY            PIC X(12).
           05  CONF-BROKER-REF            PIC X(14).
           05  CONF-SURVEYOR-REF          PIC X(12).
           05  CONF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONF-COUNTRY-CODE          PIC X(2).
           05  CONF-SETTLEMENT-DATE       PIC 9(8).
           05  CONF-SETTLEMENT-DATE-R REDEFINES CONF-SETTLEMENT-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-UPDATED-TS            PIC X(26).
           05  CONF-STATUS-CODE           PIC X(3).
           05  CONF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONF-CANCELLED-FLAG        PIC X.
           05  CONF-VESSEL-NAME           PIC X(40).
           05  CONF-FILLER          PIC X(16).
