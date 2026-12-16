      * ==================================================================
      * COPYBOOK : TARO00AT - OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO00AT.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(10).
           05  TARO-PORT-OF-LOADING       PIC X(5).
           05  TARO-PORT-OF-DISCHARGE     PIC X(5).
           05  TARO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARO-UPDATED-TS            PIC X(26).
           05  TARO-EXPIRY-DATE           PIC 9(8).
           05  TARO-EXPIRY-DATE-R REDEFINES TARO-EXPIRY-DATE.
               10  TARO-YYYY  PIC 9(4).
               10  TARO-MM    PIC 99.
               10  TARO-DD    PIC 99.
           05  TARO-LINE-COUNT            PIC S9(9) COMP.
           05  TARO-VESSEL-NAME           PIC X(40).
           05  TARO-CONTACT-EMAIL         PIC X(80).
           05  TARO-BROKER-REF            PIC X(14).
           05  TARO-FILLER          PIC X(21).
