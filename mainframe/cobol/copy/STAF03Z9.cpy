      * ==================================================================
      * COPYBOOK : STAF03Z9 - BALTIC FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF03Z9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(10).
           05  STAF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAF-VESSEL-NAME           PIC X(40).
           05  STAF-PERIL-CODE            PIC X(4).
           05  STAF-LIEN-FLAG             PIC X.
           05  STAF-REMARKS               PIC X(120).
           05  STAF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAF-FILLER          PIC X(37).
