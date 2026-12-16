      * ==================================================================
      * COPYBOOK : CONS05UY - APAC1STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS05UY.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONS-CREATED-BY            PIC X(12).
           05  CONS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONS-REMARKS               PIC X(120).
           05  CONS-FILLER          PIC X(26).
