      * ==================================================================
      * COPYBOOK : DEDP010V - EMEA PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP010V.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(10).
           05  DEDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDP-LIEN-FLAG             PIC X.
           05  DEDP-APPROVED-FLAG         PIC X.
           05  DEDP-CANCELLED-FLAG        PIC X.
           05  DEDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDP-PORT-OF-LOADING       PIC X(5).
           05  DEDP-CURRENCY-CODE         PIC X(3).
           05  DEDP-UPDATED-TS            PIC X(26).
           05  DEDP-FILLER          PIC X(23).
