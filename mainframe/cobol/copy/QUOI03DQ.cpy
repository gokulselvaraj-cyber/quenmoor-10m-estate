      * ==================================================================
      * COPYBOOK : QUOI03DQ - GULF INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI03DQ.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(12).
           05  QUOI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOI-LIEN-FLAG             PIC X.
           05  QUOI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOI-QUANTITY              PIC S9(9) COMP.
           05  QUOI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOI-CONTACT-EMAIL         PIC X(80).
           05  QUOI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOI-CARGO-CLASS           PIC X(4).
           05  QUOI-STATUS-CODE           PIC X(3).
           05  QUOI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOI-CREATED-BY            PIC X(12).
           05  QUOI-FILLER          PIC X(30).
