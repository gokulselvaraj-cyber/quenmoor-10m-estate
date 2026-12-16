      * ==================================================================
      * COPYBOOK : TARO05AT - EMEA1OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO05AT.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(12).
           05  TARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARO-CREATED-TS            PIC X(26).
           05  TARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARO-SETTLEMENT-DATE       PIC 9(8).
           05  TARO-SETTLEMENT-DATE-R REDEFINES TARO-SETTLEMENT-DATE.
               10  TARO-YYYY  PIC 9(4).
               10  TARO-MM    PIC 99.
               10  TARO-DD    PIC 99.
           05  TARO-LIEN-FLAG             PIC X.
           05  TARO-PERIL-CODE            PIC X(4).
           05  TARO-PORT-OF-DISCHARGE     PIC X(5).
           05  TARO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARO-VESSEL-NAME           PIC X(40).
           05  TARO-CREATED-BY            PIC X(12).
           05  TARO-FILLER          PIC X(21).
