      * ==================================================================
      * COPYBOOK : CESL04ZV - LEVANT LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL04ZV.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(16).
           05  CESL-VESSEL-NAME           PIC X(40).
           05  CESL-INSURED-NAME          PIC X(60).
           05  CESL-COUNTRY-CODE          PIC X(2).
           05  CESL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESL-BROKER-REF            PIC X(14).
           05  CESL-STATUS-CODE           PIC X(3).
           05  CESL-CREATED-BY            PIC X(12).
           05  CESL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESL-EFFECTIVE-DATE        PIC 9(8).
           05  CESL-EFFECTIVE-DATE-R REDEFINES CESL-EFFECTIVE-DATE.
               10  CESL-YYYY  PIC 9(4).
               10  CESL-MM    PIC 99.
               10  CESL-DD    PIC 99.
           05  CESL-SURVEYOR-REF          PIC X(12).
           05  CESL-CURRENCY-CODE         PIC X(3).
           05  CESL-PORT-OF-LOADING       PIC X(5).
           05  CESL-FILLER          PIC X(35).
