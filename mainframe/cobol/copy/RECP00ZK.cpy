      * ==================================================================
      * COPYBOOK : RECP00ZK - EMEA PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP00ZK.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(16).
           05  RECP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECP-CREATED-BY            PIC X(12).
           05  RECP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECP-CONTACT-EMAIL         PIC X(80).
           05  RECP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECP-VESSEL-NAME           PIC X(40).
           05  RECP-APPROVED-FLAG         PIC X.
           05  RECP-FILLER          PIC X(24).
