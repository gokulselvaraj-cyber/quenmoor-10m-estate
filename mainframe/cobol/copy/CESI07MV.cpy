      * ==================================================================
      * COPYBOOK : CESI07MV - IBERIA1INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI07MV.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(16).
           05  CESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESI-CARGO-CLASS           PIC X(4).
           05  CESI-INSURED-NAME          PIC X(60).
           05  CESI-CANCELLED-FLAG        PIC X.
           05  CESI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESI-PRIORITY              PIC S9(9) COMP.
           05  CESI-SURVEYOR-REF          PIC X(12).
           05  CESI-FILLER          PIC X(23).
