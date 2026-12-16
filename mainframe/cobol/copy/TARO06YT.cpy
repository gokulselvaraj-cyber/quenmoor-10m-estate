      * ==================================================================
      * COPYBOOK : TARO06YT - NORDIC1OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO06YT.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(16).
           05  TARO-PORT-OF-DISCHARGE     PIC X(5).
           05  TARO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARO-CARGO-CLASS           PIC X(4).
           05  TARO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARO-CREATED-TS            PIC X(26).
           05  TARO-LIEN-FLAG             PIC X.
           05  TARO-LINE-COUNT            PIC S9(9) COMP.
           05  TARO-FILLER          PIC X(21).
