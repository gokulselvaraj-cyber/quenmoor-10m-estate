      * ==================================================================
      * COPYBOOK : INVM062F - APAC1MARINE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVM062F.
           05  INVM-REC-TYPE        PIC X(2).
           05  INVM-INVOICE-NO            PIC X(12).
           05  INVM-MARINE-REF            PIC X(10).
           05  INVM-CREATED-BY            PIC X(12).
           05  INVM-INSURED-NAME          PIC X(60).
           05  INVM-PERIL-CODE            PIC X(4).
           05  INVM-LIEN-FLAG             PIC X.
           05  INVM-COUNTRY-CODE          PIC X(2).
           05  INVM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVM-CREATED-TS            PIC X(26).
           05  INVM-FILLER          PIC X(31).
