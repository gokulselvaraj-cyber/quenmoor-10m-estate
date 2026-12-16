      * ==================================================================
      * COPYBOOK : PORC01L2 - APAC CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC01L2.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(12).
           05  PORC-VOYAGE-REF            PIC X(16).
           05  PORC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORC-SURVEYOR-REF          PIC X(12).
           05  PORC-INSURED-NAME          PIC X(60).
           05  PORC-PERIL-CODE            PIC X(4).
           05  PORC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORC-CURRENCY-CODE         PIC X(3).
           05  PORC-FILLER          PIC X(30).
