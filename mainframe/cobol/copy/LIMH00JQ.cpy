      * ==================================================================
      * COPYBOOK : LIMH00JQ - HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH00JQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(12).
           05  LIMH-CREATED-TS            PIC X(26).
           05  LIMH-CREATED-BY            PIC X(12).
           05  LIMH-STATUS-CODE           PIC X(3).
           05  LIMH-CANCELLED-FLAG        PIC X.
           05  LIMH-PORT-OF-LOADING       PIC X(5).
           05  LIMH-EFFECTIVE-DATE        PIC 9(8).
           05  LIMH-EFFECTIVE-DATE-R REDEFINES LIMH-EFFECTIVE-DATE.
               10  LIMH-YYYY  PIC 9(4).
               10  LIMH-MM    PIC 99.
               10  LIMH-DD    PIC 99.
           05  LIMH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMH-COUNTRY-CODE          PIC X(2).
           05  LIMH-INSURED-NAME          PIC X(60).
           05  LIMH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMH-CONTACT-EMAIL         PIC X(80).
           05  LIMH-FILLER          PIC X(30).
