      * ==================================================================
      * COPYBOOK : ACCP07KY - IBERIA1PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP07KY.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(16).
           05  ACCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCP-PRIORITY              PIC S9(9) COMP.
           05  ACCP-PERIL-CODE            PIC X(4).
           05  ACCP-STATUS-CODE           PIC X(3).
           05  ACCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCP-CREATED-TS            PIC X(26).
           05  ACCP-FILLER          PIC X(26).
