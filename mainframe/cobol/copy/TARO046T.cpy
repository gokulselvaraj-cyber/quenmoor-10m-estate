      * ==================================================================
      * COPYBOOK : TARO046T - BALTIC OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO046T.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(16).
           05  TARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARO-PORT-OF-LOADING       PIC X(5).
           05  TARO-STATUS-CODE           PIC X(3).
           05  TARO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARO-UPDATED-TS            PIC X(26).
           05  TARO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARO-SETTLEMENT-DATE       PIC 9(8).
           05  TARO-SETTLEMENT-DATE-R REDEFINES TARO-SETTLEMENT-DATE.
               10  TARO-YYYY  PIC 9(4).
               10  TARO-MM    PIC 99.
               10  TARO-DD    PIC 99.
           05  TARO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARO-CANCELLED-FLAG        PIC X.
           05  TARO-SURVEYOR-REF          PIC X(12).
           05  TARO-APPROVED-FLAG         PIC X.
           05  TARO-INSURED-NAME          PIC X(60).
           05  TARO-FILLER          PIC X(21).
