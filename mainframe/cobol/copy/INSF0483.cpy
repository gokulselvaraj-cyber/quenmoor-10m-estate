      * ==================================================================
      * COPYBOOK : INSF0483 - BALTIC FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF0483.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(12).
           05  INSF-CARGO-CLASS           PIC X(4).
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-EXPIRY-DATE           PIC 9(8).
           05  INSF-EXPIRY-DATE-R REDEFINES INSF-EXPIRY-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-EFFECTIVE-DATE        PIC 9(8).
           05  INSF-EFFECTIVE-DATE-R REDEFINES INSF-EFFECTIVE-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-FILLER          PIC X(19).
