      * ==================================================================
      * COPYBOOK : CESL077V - NORDIC1LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL077V.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(12).
           05  CESL-QUANTITY              PIC S9(9) COMP.
           05  CESL-VOYAGE-REF            PIC X(16).
           05  CESL-CREATED-BY            PIC X(12).
           05  CESL-PERIL-CODE            PIC X(4).
           05  CESL-PORT-OF-LOADING       PIC X(5).
           05  CESL-CREATED-TS            PIC X(26).
           05  CESL-BROKER-REF            PIC X(14).
           05  CESL-FILLER          PIC X(35).
