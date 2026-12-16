      * ==================================================================
      * COPYBOOK : CLAR07JP - IBERIA1REINSURANCE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR07JP.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAIM-NO              PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(10).
           05  CLAR-CURRENCY-CODE         PIC X(3).
           05  CLAR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAR-BROKER-REF            PIC X(14).
           05  CLAR-PORT-OF-LOADING       PIC X(5).
           05  CLAR-UPDATED-TS            PIC X(26).
           05  CLAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAR-TREATY-REF            PIC X(12).
           05  CLAR-LINE-COUNT            PIC S9(9) COMP.
           05  CLAR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAR-SURVEYOR-REF          PIC X(12).
           05  CLAR-FILLER          PIC X(29).
