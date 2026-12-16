      * ==================================================================
      * COPYBOOK : ACCP05CY - EMEA1PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP05CY.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(12).
           05  ACCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCP-LIEN-FLAG             PIC X.
           05  ACCP-CANCELLED-FLAG        PIC X.
           05  ACCP-INSURED-NAME          PIC X(60).
           05  ACCP-VESSEL-NAME           PIC X(40).
           05  ACCP-LINE-COUNT            PIC S9(9) COMP.
           05  ACCP-TREATY-REF            PIC X(12).
           05  ACCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCP-PERIL-CODE            PIC X(4).
           05  ACCP-CURRENCY-CODE         PIC X(3).
           05  ACCP-FILLER          PIC X(26).
