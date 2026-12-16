      * ==================================================================
      * COPYBOOK : ALLS04RM - LEVANT STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS04RM.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(12).
           05  ALLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLS-APPROVED-FLAG         PIC X.
           05  ALLS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLS-LIEN-FLAG             PIC X.
           05  ALLS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLS-LINE-COUNT            PIC S9(9) COMP.
           05  ALLS-CANCELLED-FLAG        PIC X.
           05  ALLS-FILLER          PIC X(26).
