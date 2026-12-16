      * ==================================================================
      * COPYBOOK : COVI0376 - IBERIA INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI0376.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(10).
           05  COVI-EFFECTIVE-DATE        PIC 9(8).
           05  COVI-EFFECTIVE-DATE-R REDEFINES COVI-EFFECTIVE-DATE.
               10  COVI-YYYY  PIC 9(4).
               10  COVI-MM    PIC 99.
               10  COVI-DD    PIC 99.
           05  COVI-CREATED-BY            PIC X(12).
           05  COVI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVI-CURRENCY-CODE         PIC X(3).
           05  COVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVI-APPROVED-FLAG         PIC X.
           05  COVI-SURVEYOR-REF          PIC X(12).
           05  COVI-BROKER-REF            PIC X(14).
           05  COVI-UPDATED-TS            PIC X(26).
           05  COVI-PORT-OF-DISCHARGE     PIC X(5).
           05  COVI-COUNTRY-CODE          PIC X(2).
           05  COVI-FILLER          PIC X(34).
