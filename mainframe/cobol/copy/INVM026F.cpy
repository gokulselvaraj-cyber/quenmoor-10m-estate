      * ==================================================================
      * COPYBOOK : INVM026F - AMER MARINE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVM026F.
           05  INVM-REC-TYPE        PIC X(2).
           05  INVM-INVOICE-NO            PIC X(12).
           05  INVM-MARINE-REF            PIC X(12).
           05  INVM-CARGO-CLASS           PIC X(4).
           05  INVM-PORT-OF-LOADING       PIC X(5).
           05  INVM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVM-UPDATED-TS            PIC X(26).
           05  INVM-REMARKS               PIC X(120).
           05  INVM-COUNTRY-CODE          PIC X(2).
           05  INVM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVM-CREATED-TS            PIC X(26).
           05  INVM-PERIL-CODE            PIC X(4).
           05  INVM-LINE-COUNT            PIC S9(9) COMP.
           05  INVM-LIEN-FLAG             PIC X.
           05  INVM-FILLER          PIC X(31).
