      * ==================================================================
      * COPYBOOK : LEDP04ND - LEVANT PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP04ND.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(16).
           05  LEDP-LINE-COUNT            PIC S9(9) COMP.
           05  LEDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDP-TREATY-REF            PIC X(12).
           05  LEDP-PERIL-CODE            PIC X(4).
           05  LEDP-PORT-OF-LOADING       PIC X(5).
           05  LEDP-CREATED-BY            PIC X(12).
           05  LEDP-CARGO-CLASS           PIC X(4).
           05  LEDP-FILLER          PIC X(17).
