      * ==================================================================
      * COPYBOOK : INSL019F - APAC LIABILITY INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL019F.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSURED-NO            PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(12).
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-LIEN-FLAG             PIC X.
           05  INSL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-APPROVED-FLAG         PIC X.
           05  INSL-REMARKS               PIC X(120).
           05  INSL-FILLER          PIC X(19).
