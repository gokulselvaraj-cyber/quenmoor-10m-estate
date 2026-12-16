      * ==================================================================
      * COPYBOOK : WARH01SN - AMER HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH01SN.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(10).
           05  WARH-PERIL-CODE            PIC X(4).
           05  WARH-INSURED-NAME          PIC X(60).
           05  WARH-APPROVED-FLAG         PIC X.
           05  WARH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARH-CARGO-CLASS           PIC X(4).
           05  WARH-VESSEL-NAME           PIC X(40).
           05  WARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARH-PORT-OF-DISCHARGE     PIC X(5).
           05  WARH-REMARKS               PIC X(120).
           05  WARH-FILLER          PIC X(39).
