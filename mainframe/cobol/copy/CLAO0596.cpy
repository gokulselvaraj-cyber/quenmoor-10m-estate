      * ==================================================================
      * COPYBOOK : CLAO0596 - EMEA1OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO0596.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(12).
           05  CLAO-CURRENCY-CODE         PIC X(3).
           05  CLAO-STATUS-CODE           PIC X(3).
           05  CLAO-VOYAGE-REF            PIC X(16).
           05  CLAO-VESSEL-NAME           PIC X(40).
           05  CLAO-SURVEYOR-REF          PIC X(12).
           05  CLAO-REMARKS               PIC X(120).
           05  CLAO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAO-FILLER          PIC X(34).
