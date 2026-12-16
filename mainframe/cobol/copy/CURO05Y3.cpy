      * ==================================================================
      * COPYBOOK : CURO05Y3 - APAC1OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO05Y3.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(12).
           05  CURO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURO-VOYAGE-REF            PIC X(16).
           05  CURO-SURVEYOR-REF          PIC X(12).
           05  CURO-EFFECTIVE-DATE        PIC 9(8).
           05  CURO-EFFECTIVE-DATE-R REDEFINES CURO-EFFECTIVE-DATE.
               10  CURO-YYYY  PIC 9(4).
               10  CURO-MM    PIC 99.
               10  CURO-DD    PIC 99.
           05  CURO-CURRENCY-CODE         PIC X(3).
           05  CURO-PRIORITY              PIC S9(9) COMP.
           05  CURO-CREATED-BY            PIC X(12).
           05  CURO-PERIL-CODE            PIC X(4).
           05  CURO-INSURED-NAME          PIC X(60).
           05  CURO-FILLER          PIC X(19).
