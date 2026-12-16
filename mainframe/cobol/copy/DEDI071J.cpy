      * ==================================================================
      * COPYBOOK : DEDI071J - NORDIC1INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI071J.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(16).
           05  DEDI-LINE-COUNT            PIC S9(9) COMP.
           05  DEDI-CURRENCY-CODE         PIC X(3).
           05  DEDI-PERIL-CODE            PIC X(4).
           05  DEDI-UPDATED-TS            PIC X(26).
           05  DEDI-VOYAGE-REF            PIC X(16).
           05  DEDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDI-QUANTITY              PIC S9(9) COMP.
           05  DEDI-FILLER          PIC X(23).
