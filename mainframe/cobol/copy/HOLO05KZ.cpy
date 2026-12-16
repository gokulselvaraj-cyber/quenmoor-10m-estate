      * ==================================================================
      * COPYBOOK : HOLO05KZ - APAC1OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO05KZ.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(16).
           05  HOLO-COUNTRY-CODE          PIC X(2).
           05  HOLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLO-LIEN-FLAG             PIC X.
           05  HOLO-VOYAGE-REF            PIC X(16).
           05  HOLO-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLO-PERIL-CODE            PIC X(4).
           05  HOLO-FILLER          PIC X(27).
