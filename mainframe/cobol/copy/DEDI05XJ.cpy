      * ==================================================================
      * COPYBOOK : DEDI05XJ - APAC1INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI05XJ.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(12).
           05  DEDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDI-UPDATED-TS            PIC X(26).
           05  DEDI-CURRENCY-CODE         PIC X(3).
           05  DEDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDI-CREATED-BY            PIC X(12).
           05  DEDI-PERIL-CODE            PIC X(4).
           05  DEDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDI-PRIORITY              PIC S9(9) COMP.
           05  DEDI-APPROVED-FLAG         PIC X.
           05  DEDI-CARGO-CLASS           PIC X(4).
           05  DEDI-FILLER          PIC X(23).
