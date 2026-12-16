      * ==================================================================
      * COPYBOOK : INCS07Y1 - GULF1STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS07Y1.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(10).
           05  INCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCS-CANCELLED-FLAG        PIC X.
           05  INCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCS-PRIORITY              PIC S9(9) COMP.
           05  INCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCS-FILLER          PIC X(17).
