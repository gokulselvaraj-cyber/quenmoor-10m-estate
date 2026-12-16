      * ==================================================================
      * COPYBOOK : QUOL04MQ - LEVANT LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL04MQ.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(12).
           05  QUOL-CREATED-TS            PIC X(26).
           05  QUOL-LIEN-FLAG             PIC X.
           05  QUOL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOL-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOL-PORT-OF-LOADING       PIC X(5).
           05  QUOL-VOYAGE-REF            PIC X(16).
           05  QUOL-CURRENCY-CODE         PIC X(3).
           05  QUOL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOL-PERIL-CODE            PIC X(4).
           05  QUOL-FILLER          PIC X(18).
