      * ==================================================================
      * COPYBOOK : ALLC06SY - NORDIC1CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC06SY.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(10).
           05  ALLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLC-CREATED-BY            PIC X(12).
           05  ALLC-LINE-COUNT            PIC S9(9) COMP.
           05  ALLC-VOYAGE-REF            PIC X(16).
           05  ALLC-LIEN-FLAG             PIC X.
           05  ALLC-CREATED-TS            PIC X(26).
           05  ALLC-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLC-FILLER          PIC X(26).
