      * ==================================================================
      * COPYBOOK : CONC06PC - NORDIC1CARGO CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC06PC.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONDITION-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(16).
           05  CONC-APPROVED-FLAG         PIC X.
           05  CONC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONC-CREATED-TS            PIC X(26).
           05  CONC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONC-SURVEYOR-REF          PIC X(12).
           05  CONC-PERIL-CODE            PIC X(4).
           05  CONC-CANCELLED-FLAG        PIC X.
           05  CONC-QUANTITY              PIC S9(9) COMP.
           05  CONC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONC-VESSEL-NAME           PIC X(40).
           05  CONC-FILLER          PIC X(16).
