      * ==================================================================
      * COPYBOOK : LEDI0541 - EMEA1INLAND LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDI0541.
           05  LEDI-REC-TYPE        PIC X(2).
           05  LEDI-LEDGER-NO             PIC X(12).
           05  LEDI-INLAND-REF            PIC X(10).
           05  LEDI-CANCELLED-FLAG        PIC X.
           05  LEDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDI-COUNTRY-CODE          PIC X(2).
           05  LEDI-LIEN-FLAG             PIC X.
           05  LEDI-VOYAGE-REF            PIC X(16).
           05  LEDI-CREATED-TS            PIC X(26).
           05  LEDI-SURVEYOR-REF          PIC X(12).
           05  LEDI-FILLER          PIC X(17).
