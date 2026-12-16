      * ==================================================================
      * COPYBOOK : PORC04X2 - LEVANT CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC04X2.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(16).
           05  PORC-QUANTITY              PIC S9(9) COMP.
           05  PORC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORC-LIEN-FLAG             PIC X.
           05  PORC-CONTACT-EMAIL         PIC X(80).
           05  PORC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORC-PORT-OF-LOADING       PIC X(5).
           05  PORC-CARGO-CLASS           PIC X(4).
           05  PORC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORC-PORT-OF-DISCHARGE     PIC X(5).
           05  PORC-TREATY-REF            PIC X(12).
           05  PORC-FILLER          PIC X(30).
