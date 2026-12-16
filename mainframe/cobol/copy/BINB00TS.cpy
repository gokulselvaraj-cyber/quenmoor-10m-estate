      * ==================================================================
      * COPYBOOK : BINB00TS - EMEA BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB00TS.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(10).
           05  BINB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINB-CREATED-TS            PIC X(26).
           05  BINB-SURVEYOR-REF          PIC X(12).
           05  BINB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINB-REMARKS               PIC X(120).
           05  BINB-UPDATED-TS            PIC X(26).
           05  BINB-VESSEL-NAME           PIC X(40).
           05  BINB-FILLER          PIC X(32).
