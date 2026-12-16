      * ==================================================================
      * COPYBOOK : TARO032T - IBERIA OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO032T.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(12).
           05  TARO-CARGO-CLASS           PIC X(4).
           05  TARO-CREATED-BY            PIC X(12).
           05  TARO-LINE-COUNT            PIC S9(9) COMP.
           05  TARO-REMARKS               PIC X(120).
           05  TARO-EFFECTIVE-DATE        PIC 9(8).
           05  TARO-EFFECTIVE-DATE-R REDEFINES TARO-EFFECTIVE-DATE.
               10  TARO-YYYY  PIC 9(4).
               10  TARO-MM    PIC 99.
               10  TARO-DD    PIC 99.
           05  TARO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARO-VOYAGE-REF            PIC X(16).
           05  TARO-FILLER          PIC X(21).
