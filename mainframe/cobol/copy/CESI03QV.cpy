      * ==================================================================
      * COPYBOOK : CESI03QV - GULF INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI03QV.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(12).
           05  CESI-REMARKS               PIC X(120).
           05  CESI-SURVEYOR-REF          PIC X(12).
           05  CESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESI-APPROVED-FLAG         PIC X.
           05  CESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESI-TREATY-REF            PIC X(12).
           05  CESI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESI-VOYAGE-REF            PIC X(16).
           05  CESI-CREATED-TS            PIC X(26).
           05  CESI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESI-FILLER          PIC X(23).
