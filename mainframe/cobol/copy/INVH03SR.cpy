      * ==================================================================
      * COPYBOOK : INVH03SR - GULF HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH03SR.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(16).
           05  INVH-UPDATED-TS            PIC X(26).
           05  INVH-PERIL-CODE            PIC X(4).
           05  INVH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVH-SURVEYOR-REF          PIC X(12).
           05  INVH-LIEN-FLAG             PIC X.
           05  INVH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVH-QUANTITY              PIC S9(9) COMP.
           05  INVH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVH-CARGO-CLASS           PIC X(4).
           05  INVH-CONTACT-EMAIL         PIC X(80).
           05  INVH-FILLER          PIC X(19).
