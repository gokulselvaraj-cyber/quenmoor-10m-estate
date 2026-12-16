      * ==================================================================
      * COPYBOOK : CLAL00KU - EMEA LIABILITY CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL00KU.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAUSE-NO             PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAL-CURRENCY-CODE         PIC X(3).
           05  CLAL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-CREATED-TS            PIC X(26).
           05  CLAL-STATUS-CODE           PIC X(3).
           05  CLAL-LIEN-FLAG             PIC X.
           05  CLAL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAL-FILLER          PIC X(22).
