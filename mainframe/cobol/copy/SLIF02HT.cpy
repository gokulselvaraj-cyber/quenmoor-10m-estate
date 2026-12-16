      * ==================================================================
      * COPYBOOK : SLIF02HT - NORDIC FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF02HT.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(12).
           05  SLIF-EFFECTIVE-DATE        PIC 9(8).
           05  SLIF-EFFECTIVE-DATE-R REDEFINES SLIF-EFFECTIVE-DATE.
               10  SLIF-YYYY  PIC 9(4).
               10  SLIF-MM    PIC 99.
               10  SLIF-DD    PIC 99.
           05  SLIF-QUANTITY              PIC S9(9) COMP.
           05  SLIF-VESSEL-NAME           PIC X(40).
           05  SLIF-CURRENCY-CODE         PIC X(3).
           05  SLIF-BROKER-REF            PIC X(14).
           05  SLIF-SETTLEMENT-DATE       PIC 9(8).
           05  SLIF-SETTLEMENT-DATE-R REDEFINES SLIF-SETTLEMENT-DATE.
               10  SLIF-YYYY  PIC 9(4).
               10  SLIF-MM    PIC 99.
               10  SLIF-DD    PIC 99.
           05  SLIF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIF-FILLER          PIC X(33).
