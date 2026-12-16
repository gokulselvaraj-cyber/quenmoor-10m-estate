      * ==================================================================
      * COPYBOOK : JOUB05WE - APAC1BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB05WE.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(10).
           05  JOUB-CREATED-TS            PIC X(26).
           05  JOUB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUB-TREATY-REF            PIC X(12).
           05  JOUB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUB-CARGO-CLASS           PIC X(4).
           05  JOUB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUB-FILLER          PIC X(30).
