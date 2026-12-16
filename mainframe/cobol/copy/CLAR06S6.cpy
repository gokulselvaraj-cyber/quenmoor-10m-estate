      * ==================================================================
      * COPYBOOK : CLAR06S6 - NORDIC1REINSURANCE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR06S6.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAUSE-NO             PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(16).
           05  CLAR-BROKER-REF            PIC X(14).
           05  CLAR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAR-UPDATED-TS            PIC X(26).
           05  CLAR-INSURED-NAME          PIC X(60).
           05  CLAR-TREATY-REF            PIC X(12).
           05  CLAR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAR-APPROVED-FLAG         PIC X.
           05  CLAR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAR-PORT-OF-LOADING       PIC X(5).
           05  CLAR-QUANTITY              PIC S9(9) COMP.
           05  CLAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAR-FILLER          PIC X(22).
