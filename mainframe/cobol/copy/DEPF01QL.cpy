      * ==================================================================
      * COPYBOOK : DEPF01QL - AMER FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF01QL.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(10).
           05  DEPF-APPROVED-FLAG         PIC X.
           05  DEPF-CREATED-TS            PIC X(26).
           05  DEPF-CANCELLED-FLAG        PIC X.
           05  DEPF-COUNTRY-CODE          PIC X(2).
           05  DEPF-CARGO-CLASS           PIC X(4).
           05  DEPF-PRIORITY              PIC S9(9) COMP.
           05  DEPF-CREATED-BY            PIC X(12).
           05  DEPF-TREATY-REF            PIC X(12).
           05  DEPF-EFFECTIVE-DATE        PIC 9(8).
           05  DEPF-EFFECTIVE-DATE-R REDEFINES DEPF-EFFECTIVE-DATE.
               10  DEPF-YYYY  PIC 9(4).
               10  DEPF-MM    PIC 99.
               10  DEPF-DD    PIC 99.
           05  DEPF-EXPIRY-DATE           PIC 9(8).
           05  DEPF-EXPIRY-DATE-R REDEFINES DEPF-EXPIRY-DATE.
               10  DEPF-YYYY  PIC 9(4).
               10  DEPF-MM    PIC 99.
               10  DEPF-DD    PIC 99.
           05  DEPF-FILLER          PIC X(37).
