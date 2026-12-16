      * ==================================================================
      * COPYBOOK : COMS05H6 - EMEA1STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS05H6.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(10).
           05  COMS-CREATED-BY            PIC X(12).
           05  COMS-BROKER-REF            PIC X(14).
           05  COMS-REMARKS               PIC X(120).
           05  COMS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMS-PERIL-CODE            PIC X(4).
           05  COMS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMS-CANCELLED-FLAG        PIC X.
           05  COMS-CREATED-TS            PIC X(26).
           05  COMS-VOYAGE-REF            PIC X(16).
           05  COMS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMS-FILLER          PIC X(34).
