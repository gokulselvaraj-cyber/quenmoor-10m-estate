      * ==================================================================
      * COPYBOOK : ACCM06VY - NORDIC1MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM06VY.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(10).
           05  ACCM-PORT-OF-LOADING       PIC X(5).
           05  ACCM-CARGO-CLASS           PIC X(4).
           05  ACCM-APPROVED-FLAG         PIC X.
           05  ACCM-QUANTITY              PIC S9(9) COMP.
           05  ACCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCM-PERIL-CODE            PIC X(4).
           05  ACCM-CONTACT-EMAIL         PIC X(80).
           05  ACCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCM-CREATED-TS            PIC X(26).
           05  ACCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCM-FILLER          PIC X(38).
