      * ==================================================================
      * COPYBOOK : RECP07JN - IBERIA1PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP07JN.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(16).
           05  RECP-CONTACT-EMAIL         PIC X(80).
           05  RECP-VESSEL-NAME           PIC X(40).
           05  RECP-CANCELLED-FLAG        PIC X.
           05  RECP-UPDATED-TS            PIC X(26).
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECP-COUNTRY-CODE          PIC X(2).
           05  RECP-PRIORITY              PIC S9(9) COMP.
           05  RECP-FILLER          PIC X(27).
