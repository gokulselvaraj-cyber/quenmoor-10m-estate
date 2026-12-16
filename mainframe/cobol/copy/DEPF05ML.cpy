      * ==================================================================
      * COPYBOOK : DEPF05ML - APAC1FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF05ML.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(12).
           05  DEPF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPF-INSURED-NAME          PIC X(60).
           05  DEPF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPF-REMARKS               PIC X(120).
           05  DEPF-CREATED-TS            PIC X(26).
           05  DEPF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPF-FILLER          PIC X(37).
