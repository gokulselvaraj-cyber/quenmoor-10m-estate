      * ==================================================================
      * COPYBOOK : RECP06ZN - NORDIC1PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP06ZN.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(16).
           05  RECP-SURVEYOR-REF          PIC X(12).
           05  RECP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECP-COUNTRY-CODE          PIC X(2).
           05  RECP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECP-LIEN-FLAG             PIC X.
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-CARGO-CLASS           PIC X(4).
           05  RECP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-FILLER          PIC X(27).
