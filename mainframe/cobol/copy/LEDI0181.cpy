      * ==================================================================
      * COPYBOOK : LEDI0181 - APAC INLAND LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDI0181.
           05  LEDI-REC-TYPE        PIC X(2).
           05  LEDI-LEDGER-NO             PIC X(12).
           05  LEDI-INLAND-REF            PIC X(10).
           05  LEDI-SURVEYOR-REF          PIC X(12).
           05  LEDI-CANCELLED-FLAG        PIC X.
           05  LEDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDI-CARGO-CLASS           PIC X(4).
           05  LEDI-CONTACT-EMAIL         PIC X(80).
           05  LEDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDI-PRIORITY              PIC S9(9) COMP.
           05  LEDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDI-PERIL-CODE            PIC X(4).
           05  LEDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDI-FILLER          PIC X(17).
