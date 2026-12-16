      * ==================================================================
      * COPYBOOK : CONI009A - INLAND CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI009A.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONTAINER-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(10).
           05  CONI-VOYAGE-REF            PIC X(16).
           05  CONI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONI-CREATED-TS            PIC X(26).
           05  CONI-PRIORITY              PIC S9(9) COMP.
           05  CONI-CANCELLED-FLAG        PIC X.
           05  CONI-FILLER          PIC X(38).
