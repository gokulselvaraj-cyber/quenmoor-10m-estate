      * ==================================================================
      * COPYBOOK : CONI05TA - APAC1INLAND CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI05TA.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONTAINER-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(10).
           05  CONI-BROKER-REF            PIC X(14).
           05  CONI-QUANTITY              PIC S9(9) COMP.
           05  CONI-SURVEYOR-REF          PIC X(12).
           05  CONI-CURRENCY-CODE         PIC X(3).
           05  CONI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-EFFECTIVE-DATE        PIC 9(8).
           05  CONI-EFFECTIVE-DATE-R REDEFINES CONI-EFFECTIVE-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-APPROVED-FLAG         PIC X.
           05  CONI-FILLER          PIC X(38).
