      * ==================================================================
      * COPYBOOK : CONI045A - BALTIC INLAND CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI045A.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONTAINER-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(10).
           05  CONI-REMARKS               PIC X(120).
           05  CONI-EFFECTIVE-DATE        PIC 9(8).
           05  CONI-EFFECTIVE-DATE-R REDEFINES CONI-EFFECTIVE-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-PORT-OF-LOADING       PIC X(5).
           05  CONI-INSURED-NAME          PIC X(60).
           05  CONI-VESSEL-NAME           PIC X(40).
           05  CONI-SETTLEMENT-DATE       PIC 9(8).
           05  CONI-SETTLEMENT-DATE-R REDEFINES CONI-SETTLEMENT-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONI-CREATED-BY            PIC X(12).
           05  CONI-FILLER          PIC X(38).
