      * ==================================================================
      * COPYBOOK : LEDI0041 - INLAND LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDI0041.
           05  LEDI-REC-TYPE        PIC X(2).
           05  LEDI-LEDGER-NO             PIC X(12).
           05  LEDI-INLAND-REF            PIC X(12).
           05  LEDI-COUNTRY-CODE          PIC X(2).
           05  LEDI-VESSEL-NAME           PIC X(40).
           05  LEDI-CANCELLED-FLAG        PIC X.
           05  LEDI-VOYAGE-REF            PIC X(16).
           05  LEDI-INSURED-NAME          PIC X(60).
           05  LEDI-CARGO-CLASS           PIC X(4).
           05  LEDI-PERIL-CODE            PIC X(4).
           05  LEDI-UPDATED-TS            PIC X(26).
           05  LEDI-APPROVED-FLAG         PIC X.
           05  LEDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDI-QUANTITY              PIC S9(9) COMP.
           05  LEDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDI-FILLER          PIC X(17).
