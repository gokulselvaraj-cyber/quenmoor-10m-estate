      * ==================================================================
      * COPYBOOK : STAR01NX - APAC REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR01NX.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(10).
           05  STAR-SETTLEMENT-DATE       PIC 9(8).
           05  STAR-SETTLEMENT-DATE-R REDEFINES STAR-SETTLEMENT-DATE.
               10  STAR-YYYY  PIC 9(4).
               10  STAR-MM    PIC 99.
               10  STAR-DD    PIC 99.
           05  STAR-APPROVED-FLAG         PIC X.
           05  STAR-CONTACT-EMAIL         PIC X(80).
           05  STAR-EFFECTIVE-DATE        PIC 9(8).
           05  STAR-EFFECTIVE-DATE-R REDEFINES STAR-EFFECTIVE-DATE.
               10  STAR-YYYY  PIC 9(4).
               10  STAR-MM    PIC 99.
               10  STAR-DD    PIC 99.
           05  STAR-UPDATED-TS            PIC X(26).
           05  STAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAR-LINE-COUNT            PIC S9(9) COMP.
           05  STAR-COUNTRY-CODE          PIC X(2).
           05  STAR-CARGO-CLASS           PIC X(4).
           05  STAR-CREATED-BY            PIC X(12).
           05  STAR-REMARKS               PIC X(120).
           05  STAR-FILLER          PIC X(37).
