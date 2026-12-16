      * ==================================================================
      * COPYBOOK : TARO01YT - AMER OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO01YT.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(12).
           05  TARO-UPDATED-TS            PIC X(26).
           05  TARO-SURVEYOR-REF          PIC X(12).
           05  TARO-VESSEL-NAME           PIC X(40).
           05  TARO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARO-APPROVED-FLAG         PIC X.
           05  TARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARO-INSURED-NAME          PIC X(60).
           05  TARO-QUANTITY              PIC S9(9) COMP.
           05  TARO-FILLER          PIC X(21).
