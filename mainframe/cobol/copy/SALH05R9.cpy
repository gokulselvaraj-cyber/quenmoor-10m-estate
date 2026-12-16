      * ==================================================================
      * COPYBOOK : SALH05R9 - APAC1HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH05R9.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(10).
           05  SALH-LIEN-FLAG             PIC X.
           05  SALH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALH-CREATED-BY            PIC X(12).
           05  SALH-STATUS-CODE           PIC X(3).
           05  SALH-UPDATED-TS            PIC X(26).
           05  SALH-QUANTITY              PIC S9(9) COMP.
           05  SALH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALH-EFFECTIVE-DATE        PIC 9(8).
           05  SALH-EFFECTIVE-DATE-R REDEFINES SALH-EFFECTIVE-DATE.
               10  SALH-YYYY  PIC 9(4).
               10  SALH-MM    PIC 99.
               10  SALH-DD    PIC 99.
           05  SALH-COUNTRY-CODE          PIC X(2).
           05  SALH-FILLER          PIC X(37).
