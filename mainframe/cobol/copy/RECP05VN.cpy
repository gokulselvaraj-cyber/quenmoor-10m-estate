      * ==================================================================
      * COPYBOOK : RECP05VN - APAC1PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP05VN.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(16).
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECP-INSURED-NAME          PIC X(60).
           05  RECP-LIEN-FLAG             PIC X.
           05  RECP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECP-STATUS-CODE           PIC X(3).
           05  RECP-BROKER-REF            PIC X(14).
           05  RECP-VESSEL-NAME           PIC X(40).
           05  RECP-FILLER          PIC X(27).
