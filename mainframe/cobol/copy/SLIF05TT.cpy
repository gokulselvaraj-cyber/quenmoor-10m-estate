      * ==================================================================
      * COPYBOOK : SLIF05TT - APAC1FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF05TT.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(10).
           05  SLIF-UPDATED-TS            PIC X(26).
           05  SLIF-TREATY-REF            PIC X(12).
           05  SLIF-VOYAGE-REF            PIC X(16).
           05  SLIF-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIF-COUNTRY-CODE          PIC X(2).
           05  SLIF-REMARKS               PIC X(120).
           05  SLIF-STATUS-CODE           PIC X(3).
           05  SLIF-EFFECTIVE-DATE        PIC 9(8).
           05  SLIF-EFFECTIVE-DATE-R REDEFINES SLIF-EFFECTIVE-DATE.
               10  SLIF-YYYY  PIC 9(4).
               10  SLIF-MM    PIC 99.
               10  SLIF-DD    PIC 99.
           05  SLIF-SETTLEMENT-DATE       PIC 9(8).
           05  SLIF-SETTLEMENT-DATE-R REDEFINES SLIF-SETTLEMENT-DATE.
               10  SLIF-YYYY  PIC 9(4).
               10  SLIF-MM    PIC 99.
               10  SLIF-DD    PIC 99.
           05  SLIF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIF-FILLER          PIC X(33).
