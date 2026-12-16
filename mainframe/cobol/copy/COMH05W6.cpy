      * ==================================================================
      * COPYBOOK : COMH05W6 - APAC1HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH05W6.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(16).
           05  COMH-INSURED-NAME          PIC X(60).
           05  COMH-EFFECTIVE-DATE        PIC 9(8).
           05  COMH-EFFECTIVE-DATE-R REDEFINES COMH-EFFECTIVE-DATE.
               10  COMH-YYYY  PIC 9(4).
               10  COMH-MM    PIC 99.
               10  COMH-DD    PIC 99.
           05  COMH-PERIL-CODE            PIC X(4).
           05  COMH-SETTLEMENT-DATE       PIC 9(8).
           05  COMH-SETTLEMENT-DATE-R REDEFINES COMH-SETTLEMENT-DATE.
               10  COMH-YYYY  PIC 9(4).
               10  COMH-MM    PIC 99.
               10  COMH-DD    PIC 99.
           05  COMH-CURRENCY-CODE         PIC X(3).
           05  COMH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMH-CREATED-BY            PIC X(12).
           05  COMH-FILLER          PIC X(22).
