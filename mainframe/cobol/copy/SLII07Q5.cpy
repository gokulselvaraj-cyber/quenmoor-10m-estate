      * ==================================================================
      * COPYBOOK : SLII07Q5 - IBERIA1INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII07Q5.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(10).
           05  SLII-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLII-PERIL-CODE            PIC X(4).
           05  SLII-SURVEYOR-REF          PIC X(12).
           05  SLII-CREATED-TS            PIC X(26).
           05  SLII-LIEN-FLAG             PIC X.
           05  SLII-STATUS-CODE           PIC X(3).
           05  SLII-CARGO-CLASS           PIC X(4).
           05  SLII-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLII-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLII-FILLER          PIC X(21).
