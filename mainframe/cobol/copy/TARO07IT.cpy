      * ==================================================================
      * COPYBOOK : TARO07IT - IBERIA1OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO07IT.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(12).
           05  TARO-CARGO-CLASS           PIC X(4).
           05  TARO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARO-QUANTITY              PIC S9(9) COMP.
           05  TARO-CURRENCY-CODE         PIC X(3).
           05  TARO-VOYAGE-REF            PIC X(16).
           05  TARO-SETTLEMENT-DATE       PIC 9(8).
           05  TARO-SETTLEMENT-DATE-R REDEFINES TARO-SETTLEMENT-DATE.
               10  TARO-YYYY  PIC 9(4).
               10  TARO-MM    PIC 99.
               10  TARO-DD    PIC 99.
           05  TARO-COUNTRY-CODE          PIC X(2).
           05  TARO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARO-PORT-OF-DISCHARGE     PIC X(5).
           05  TARO-PRIORITY              PIC S9(9) COMP.
           05  TARO-VESSEL-NAME           PIC X(40).
           05  TARO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARO-FILLER          PIC X(21).
