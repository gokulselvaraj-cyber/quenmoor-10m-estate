      * ==================================================================
      * COPYBOOK : CEST001J - TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST001J.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(16).
           05  CEST-CARGO-CLASS           PIC X(4).
           05  CEST-LIEN-FLAG             PIC X.
           05  CEST-CREATED-TS            PIC X(26).
           05  CEST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CEST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CEST-QUANTITY              PIC S9(9) COMP.
           05  CEST-CONTACT-EMAIL         PIC X(80).
           05  CEST-PRIORITY              PIC S9(9) COMP.
           05  CEST-FILLER          PIC X(23).
