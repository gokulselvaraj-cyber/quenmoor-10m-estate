      * ==================================================================
      * COPYBOOK : INVM07QF - IBERIA1MARINE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVM07QF.
           05  INVM-REC-TYPE        PIC X(2).
           05  INVM-INVOICE-NO            PIC X(12).
           05  INVM-MARINE-REF            PIC X(10).
           05  INVM-REMARKS               PIC X(120).
           05  INVM-CANCELLED-FLAG        PIC X.
           05  INVM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVM-BROKER-REF            PIC X(14).
           05  INVM-LIEN-FLAG             PIC X.
           05  INVM-VOYAGE-REF            PIC X(16).
           05  INVM-TREATY-REF            PIC X(12).
           05  INVM-PERIL-CODE            PIC X(4).
           05  INVM-CREATED-TS            PIC X(26).
           05  INVM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVM-QUANTITY              PIC S9(9) COMP.
           05  INVM-FILLER          PIC X(31).
