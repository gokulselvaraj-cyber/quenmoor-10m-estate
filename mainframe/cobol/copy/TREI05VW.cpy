      * ==================================================================
      * COPYBOOK : TREI05VW - APAC1INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI05VW.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(10).
           05  TREI-EFFECTIVE-DATE        PIC 9(8).
           05  TREI-EFFECTIVE-DATE-R REDEFINES TREI-EFFECTIVE-DATE.
               10  TREI-YYYY  PIC 9(4).
               10  TREI-MM    PIC 99.
               10  TREI-DD    PIC 99.
           05  TREI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREI-CURRENCY-CODE         PIC X(3).
           05  TREI-VOYAGE-REF            PIC X(16).
           05  TREI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREI-REMARKS               PIC X(120).
           05  TREI-BROKER-REF            PIC X(14).
           05  TREI-FILLER          PIC X(36).
