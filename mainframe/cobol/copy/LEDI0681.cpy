      * ==================================================================
      * COPYBOOK : LEDI0681 - AMER1INLAND LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDI0681.
           05  LEDI-REC-TYPE        PIC X(2).
           05  LEDI-LEDGER-NO             PIC X(12).
           05  LEDI-INLAND-REF            PIC X(16).
           05  LEDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDI-EFFECTIVE-DATE        PIC 9(8).
           05  LEDI-EFFECTIVE-DATE-R REDEFINES LEDI-EFFECTIVE-DATE.
               10  LEDI-YYYY  PIC 9(4).
               10  LEDI-MM    PIC 99.
               10  LEDI-DD    PIC 99.
           05  LEDI-STATUS-CODE           PIC X(3).
           05  LEDI-UPDATED-TS            PIC X(26).
           05  LEDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDI-CREATED-TS            PIC X(26).
           05  LEDI-CARGO-CLASS           PIC X(4).
           05  LEDI-VESSEL-NAME           PIC X(40).
           05  LEDI-FILLER          PIC X(17).
