      * ==================================================================
      * COPYBOOK : STAS03P9 - GULF STORAGE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAS03P9.
           05  STAS-REC-TYPE        PIC X(2).
           05  STAS-STATEMENT-NO          PIC X(12).
           05  STAS-STORAGE-REF           PIC X(16).
           05  STAS-BROKER-REF            PIC X(14).
           05  STAS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAS-REMARKS               PIC X(120).
           05  STAS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAS-CREATED-TS            PIC X(26).
           05  STAS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAS-QUANTITY              PIC S9(9) COMP.
           05  STAS-FILLER          PIC X(37).
