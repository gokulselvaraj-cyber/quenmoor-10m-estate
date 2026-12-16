      * ==================================================================
      * COPYBOOK : CLAB06TU - NORDIC1BROKER CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB06TU.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAUSE-NO             PIC X(12).
           05  CLAB-BROKER-REF            PIC X(10).
           05  CLAB-REMARKS               PIC X(120).
           05  CLAB-PERIL-CODE            PIC X(4).
           05  CLAB-EFFECTIVE-DATE        PIC 9(8).
           05  CLAB-EFFECTIVE-DATE-R REDEFINES CLAB-EFFECTIVE-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-CURRENCY-CODE         PIC X(3).
           05  CLAB-STATUS-CODE           PIC X(3).
           05  CLAB-UPDATED-TS            PIC X(26).
           05  CLAB-CREATED-BY            PIC X(12).
           05  CLAB-PRIORITY              PIC S9(9) COMP.
           05  CLAB-SETTLEMENT-DATE       PIC 9(8).
           05  CLAB-SETTLEMENT-DATE-R REDEFINES CLAB-SETTLEMENT-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-INSURED-NAME          PIC X(60).
           05  CLAB-FILLER          PIC X(34).
