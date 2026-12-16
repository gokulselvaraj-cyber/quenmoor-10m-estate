      * ==================================================================
      * COPYBOOK : TARO00UT - EMEA OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO00UT.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(16).
           05  TARO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARO-CANCELLED-FLAG        PIC X.
           05  TARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARO-VESSEL-NAME           PIC X(40).
           05  TARO-LIEN-FLAG             PIC X.
           05  TARO-CREATED-BY            PIC X(12).
           05  TARO-VOYAGE-REF            PIC X(16).
           05  TARO-LINE-COUNT            PIC S9(9) COMP.
           05  TARO-SURVEYOR-REF          PIC X(12).
           05  TARO-BROKER-REF            PIC X(14).
           05  TARO-CREATED-TS            PIC X(26).
           05  TARO-PORT-OF-DISCHARGE     PIC X(5).
           05  TARO-FILLER          PIC X(21).
