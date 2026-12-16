      * ==================================================================
      * COPYBOOK : CESH033J - IBERIA HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH033J.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(12).
           05  CESH-TREATY-REF            PIC X(12).
           05  CESH-PERIL-CODE            PIC X(4).
           05  CESH-VOYAGE-REF            PIC X(16).
           05  CESH-CREATED-TS            PIC X(26).
           05  CESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESH-CARGO-CLASS           PIC X(4).
           05  CESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESH-FILLER          PIC X(23).
