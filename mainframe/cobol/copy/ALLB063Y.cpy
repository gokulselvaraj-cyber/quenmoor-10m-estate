      * ==================================================================
      * COPYBOOK : ALLB063Y - APAC1BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB063Y.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(10).
           05  ALLB-APPROVED-FLAG         PIC X.
           05  ALLB-INSURED-NAME          PIC X(60).
           05  ALLB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLB-QUANTITY              PIC S9(9) COMP.
           05  ALLB-UPDATED-TS            PIC X(26).
           05  ALLB-VOYAGE-REF            PIC X(16).
           05  ALLB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLB-FILLER          PIC X(38).
