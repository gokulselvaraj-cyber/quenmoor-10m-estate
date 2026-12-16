      * ==================================================================
      * COPYBOOK : CLAR01FP - APAC REINSURANCE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR01FP.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAIM-NO              PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(12).
           05  CLAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAR-UPDATED-TS            PIC X(26).
           05  CLAR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAR-QUANTITY              PIC S9(9) COMP.
           05  CLAR-LINE-COUNT            PIC S9(9) COMP.
           05  CLAR-STATUS-CODE           PIC X(3).
           05  CLAR-CURRENCY-CODE         PIC X(3).
           05  CLAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAR-FILLER          PIC X(29).
