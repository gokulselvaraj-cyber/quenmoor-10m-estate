      * ==================================================================
      * COPYBOOK : TARO04QT - LEVANT OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO04QT.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(16).
           05  TARO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARO-VESSEL-NAME           PIC X(40).
           05  TARO-PORT-OF-DISCHARGE     PIC X(5).
           05  TARO-PORT-OF-LOADING       PIC X(5).
           05  TARO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARO-VOYAGE-REF            PIC X(16).
           05  TARO-INSURED-NAME          PIC X(60).
           05  TARO-COUNTRY-CODE          PIC X(2).
           05  TARO-EFFECTIVE-DATE        PIC 9(8).
           05  TARO-EFFECTIVE-DATE-R REDEFINES TARO-EFFECTIVE-DATE.
               10  TARO-YYYY  PIC 9(4).
               10  TARO-MM    PIC 99.
               10  TARO-DD    PIC 99.
           05  TARO-CANCELLED-FLAG        PIC X.
           05  TARO-EXPIRY-DATE           PIC 9(8).
           05  TARO-EXPIRY-DATE-R REDEFINES TARO-EXPIRY-DATE.
               10  TARO-YYYY  PIC 9(4).
               10  TARO-MM    PIC 99.
               10  TARO-DD    PIC 99.
           05  TARO-FILLER          PIC X(21).
