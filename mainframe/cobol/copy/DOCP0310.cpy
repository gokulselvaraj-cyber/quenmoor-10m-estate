      * ==================================================================
      * COPYBOOK : DOCP0310 - IBERIA PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP0310.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(12).
           05  DOCP-TREATY-REF            PIC X(12).
           05  DOCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCP-CURRENCY-CODE         PIC X(3).
           05  DOCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCP-VESSEL-NAME           PIC X(40).
           05  DOCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCP-PERIL-CODE            PIC X(4).
           05  DOCP-FILLER          PIC X(28).
