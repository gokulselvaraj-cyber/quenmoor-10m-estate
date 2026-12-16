      * ==================================================================
      * COPYBOOK : EXCC07OF - IBERIA1CARGO EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC07OF.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCESS-NO             PIC X(12).
           05  EXCC-CARGO-REF             PIC X(16).
           05  EXCC-PORT-OF-LOADING       PIC X(5).
           05  EXCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCC-TREATY-REF            PIC X(12).
           05  EXCC-CURRENCY-CODE         PIC X(3).
           05  EXCC-CARGO-CLASS           PIC X(4).
           05  EXCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCC-COUNTRY-CODE          PIC X(2).
           05  EXCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCC-FILLER          PIC X(31).
