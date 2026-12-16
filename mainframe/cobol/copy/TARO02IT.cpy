      * ==================================================================
      * COPYBOOK : TARO02IT - NORDIC OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO02IT.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(12).
           05  TARO-CURRENCY-CODE         PIC X(3).
           05  TARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARO-LIEN-FLAG             PIC X.
           05  TARO-LINE-COUNT            PIC S9(9) COMP.
           05  TARO-PRIORITY              PIC S9(9) COMP.
           05  TARO-BROKER-REF            PIC X(14).
           05  TARO-CREATED-TS            PIC X(26).
           05  TARO-COUNTRY-CODE          PIC X(2).
           05  TARO-FILLER          PIC X(21).
