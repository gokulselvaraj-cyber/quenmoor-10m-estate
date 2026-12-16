      * ==================================================================
      * COPYBOOK : RECM06UN - NORDIC1MARINE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM06UN.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECONCILIATION-NO     PIC X(12).
           05  RECM-MARINE-REF            PIC X(12).
           05  RECM-TREATY-REF            PIC X(12).
           05  RECM-STATUS-CODE           PIC X(3).
           05  RECM-PRIORITY              PIC S9(9) COMP.
           05  RECM-UPDATED-TS            PIC X(26).
           05  RECM-SURVEYOR-REF          PIC X(12).
           05  RECM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECM-COUNTRY-CODE          PIC X(2).
           05  RECM-APPROVED-FLAG         PIC X.
           05  RECM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECM-FILLER          PIC X(39).
