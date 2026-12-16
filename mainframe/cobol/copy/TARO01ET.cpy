      * ==================================================================
      * COPYBOOK : TARO01ET - APAC OFFSHORE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARO01ET.
           05  TARO-REC-TYPE        PIC X(2).
           05  TARO-TARIFF-NO             PIC X(12).
           05  TARO-OFFSHORE-REF          PIC X(10).
           05  TARO-REMARKS               PIC X(120).
           05  TARO-STATUS-CODE           PIC X(3).
           05  TARO-CREATED-TS            PIC X(26).
           05  TARO-COUNTRY-CODE          PIC X(2).
           05  TARO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARO-APPROVED-FLAG         PIC X.
           05  TARO-EFFECTIVE-DATE        PIC 9(8).
           05  TARO-EFFECTIVE-DATE-R REDEFINES TARO-EFFECTIVE-DATE.
               10  TARO-YYYY  PIC 9(4).
               10  TARO-MM    PIC 99.
               10  TARO-DD    PIC 99.
           05  TARO-FILLER          PIC X(21).
