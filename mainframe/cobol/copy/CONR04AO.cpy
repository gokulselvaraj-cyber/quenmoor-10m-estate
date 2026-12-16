      * ==================================================================
      * COPYBOOK : CONR04AO - BALTIC REINSURANCE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR04AO.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONDITION-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(16).
           05  CONR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONR-UPDATED-TS            PIC X(26).
           05  CONR-CREATED-BY            PIC X(12).
           05  CONR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONR-COUNTRY-CODE          PIC X(2).
           05  CONR-BROKER-REF            PIC X(14).
           05  CONR-CANCELLED-FLAG        PIC X.
           05  CONR-REMARKS               PIC X(120).
           05  CONR-LINE-COUNT            PIC S9(9) COMP.
           05  CONR-PERIL-CODE            PIC X(4).
           05  CONR-EFFECTIVE-DATE        PIC 9(8).
           05  CONR-EFFECTIVE-DATE-R REDEFINES CONR-EFFECTIVE-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-FILLER          PIC X(16).
