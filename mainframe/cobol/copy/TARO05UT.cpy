      * ==================================================================
      * COPYBOOK : TARO05UT - APAC1OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO05UT.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(10).
           05  TARO-SURVEYOR-REF          PIC X(12).
           05  TARO-PORT-OF-LOADING       PIC X(5).
           05  TARO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARO-EFFECTIVE-DATE        PIC 9(8).
           05  TARO-EFFECTIVE-DATE-R REDEFINES TARO-EFFECTIVE-DATE.
               10  TARO-YYYY  PIC 9(4).
               10  TARO-MM    PIC 99.
               10  TARO-DD    PIC 99.
           05  TARO-PORT-OF-DISCHARGE     PIC X(5).
           05  TARO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARO-CARGO-CLASS           PIC X(4).
           05  TARO-COUNTRY-CODE          PIC X(2).
           05  TARO-EXPIRY-DATE           PIC 9(8).
           05  TARO-EXPIRY-DATE-R REDEFINES TARO-EXPIRY-DATE.
               10  TARO-YYYY  PIC 9(4).
               10  TARO-MM    PIC 99.
               10  TARO-DD    PIC 99.
           05  TARO-BROKER-REF            PIC X(14).
           05  TARO-STATUS-CODE           PIC X(3).
           05  TARO-APPROVED-FLAG         PIC X.
           05  TARO-FILLER          PIC X(21).
