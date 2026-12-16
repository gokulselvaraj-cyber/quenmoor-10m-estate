      * ==================================================================
      * COPYBOOK : ALLC02CY - NORDIC CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC02CY.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(10).
           05  ALLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLC-PRIORITY              PIC S9(9) COMP.
           05  ALLC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLC-QUANTITY              PIC S9(9) COMP.
           05  ALLC-SURVEYOR-REF          PIC X(12).
           05  ALLC-PORT-OF-LOADING       PIC X(5).
           05  ALLC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLC-FILLER          PIC X(26).
