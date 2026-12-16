      * ==================================================================
      * COPYBOOK : STAO00OX - EMEA OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO00OX.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(16).
           05  STAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAO-CREATED-TS            PIC X(26).
           05  STAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAO-UPDATED-TS            PIC X(26).
           05  STAO-VOYAGE-REF            PIC X(16).
           05  STAO-CONTACT-EMAIL         PIC X(80).
           05  STAO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAO-APPROVED-FLAG         PIC X.
           05  STAO-FILLER          PIC X(25).
