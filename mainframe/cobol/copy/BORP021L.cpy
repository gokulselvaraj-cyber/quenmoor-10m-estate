      * ==================================================================
      * COPYBOOK : BORP021L - AMER PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP021L.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(12).
           05  BORP-APPROVED-FLAG         PIC X.
           05  BORP-CREATED-BY            PIC X(12).
           05  BORP-STATUS-CODE           PIC X(3).
           05  BORP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-CREATED-TS            PIC X(26).
           05  BORP-PORT-OF-DISCHARGE     PIC X(5).
           05  BORP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORP-VESSEL-NAME           PIC X(40).
           05  BORP-REMARKS               PIC X(120).
           05  BORP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORP-FILLER          PIC X(25).
