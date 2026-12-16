      * ==================================================================
      * COPYBOOK : WARH04KN - LEVANT HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH04KN.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(12).
           05  WARH-UPDATED-TS            PIC X(26).
           05  WARH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARH-CARGO-CLASS           PIC X(4).
           05  WARH-PRIORITY              PIC S9(9) COMP.
           05  WARH-APPROVED-FLAG         PIC X.
           05  WARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARH-CANCELLED-FLAG        PIC X.
           05  WARH-FILLER          PIC X(39).
