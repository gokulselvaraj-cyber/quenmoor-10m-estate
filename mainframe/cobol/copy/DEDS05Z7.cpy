      * ==================================================================
      * COPYBOOK : DEDS05Z7 - APAC1STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS05Z7.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(12).
           05  DEDS-SETTLEMENT-DATE       PIC 9(8).
           05  DEDS-SETTLEMENT-DATE-R REDEFINES DEDS-SETTLEMENT-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-REMARKS               PIC X(120).
           05  DEDS-EFFECTIVE-DATE        PIC 9(8).
           05  DEDS-EFFECTIVE-DATE-R REDEFINES DEDS-EFFECTIVE-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDS-COUNTRY-CODE          PIC X(2).
           05  DEDS-APPROVED-FLAG         PIC X.
           05  DEDS-BROKER-REF            PIC X(14).
           05  DEDS-PERIL-CODE            PIC X(4).
           05  DEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDS-STATUS-CODE           PIC X(3).
           05  DEDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDS-FILLER          PIC X(35).
