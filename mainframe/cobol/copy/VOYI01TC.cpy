      * ==================================================================
      * COPYBOOK : VOYI01TC - AMER INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI01TC.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(10).
           05  VOYI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYI-SETTLEMENT-DATE       PIC 9(8).
           05  VOYI-SETTLEMENT-DATE-R REDEFINES VOYI-SETTLEMENT-DATE.
               10  VOYI-YYYY  PIC 9(4).
               10  VOYI-MM    PIC 99.
               10  VOYI-DD    PIC 99.
           05  VOYI-PORT-OF-LOADING       PIC X(5).
           05  VOYI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYI-UPDATED-TS            PIC X(26).
           05  VOYI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYI-PERIL-CODE            PIC X(4).
           05  VOYI-CREATED-TS            PIC X(26).
           05  VOYI-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYI-FILLER          PIC X(16).
