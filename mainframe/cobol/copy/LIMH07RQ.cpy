      * ==================================================================
      * COPYBOOK : LIMH07RQ - IBERIA1HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH07RQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(16).
           05  LIMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMH-LIEN-FLAG             PIC X.
           05  LIMH-REMARKS               PIC X(120).
           05  LIMH-SETTLEMENT-DATE       PIC 9(8).
           05  LIMH-SETTLEMENT-DATE-R REDEFINES LIMH-SETTLEMENT-DATE.
               10  LIMH-YYYY  PIC 9(4).
               10  LIMH-MM    PIC 99.
               10  LIMH-DD    PIC 99.
           05  LIMH-EFFECTIVE-DATE        PIC 9(8).
           05  LIMH-EFFECTIVE-DATE-R REDEFINES LIMH-EFFECTIVE-DATE.
               10  LIMH-YYYY  PIC 9(4).
               10  LIMH-MM    PIC 99.
               10  LIMH-DD    PIC 99.
           05  LIMH-QUANTITY              PIC S9(9) COMP.
           05  LIMH-CANCELLED-FLAG        PIC X.
           05  LIMH-COUNTRY-CODE          PIC X(2).
           05  LIMH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMH-BROKER-REF            PIC X(14).
           05  LIMH-INSURED-NAME          PIC X(60).
           05  LIMH-FILLER          PIC X(30).
