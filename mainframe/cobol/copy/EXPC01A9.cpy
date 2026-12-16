      * ==================================================================
      * COPYBOOK : EXPC01A9 - APAC CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC01A9.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(10).
           05  EXPC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPC-REMARKS               PIC X(120).
           05  EXPC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPC-TREATY-REF            PIC X(12).
           05  EXPC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPC-BROKER-REF            PIC X(14).
           05  EXPC-FILLER          PIC X(25).
