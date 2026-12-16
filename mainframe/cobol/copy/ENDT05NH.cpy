      * ==================================================================
      * COPYBOOK : ENDT05NH - APAC1TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT05NH.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(16).
           05  ENDT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDT-CREATED-BY            PIC X(12).
           05  ENDT-COUNTRY-CODE          PIC X(2).
           05  ENDT-QUANTITY              PIC S9(9) COMP.
           05  ENDT-VOYAGE-REF            PIC X(16).
           05  ENDT-EXPIRY-DATE           PIC 9(8).
           05  ENDT-EXPIRY-DATE-R REDEFINES ENDT-EXPIRY-DATE.
               10  ENDT-YYYY  PIC 9(4).
               10  ENDT-MM    PIC 99.
               10  ENDT-DD    PIC 99.
           05  ENDT-LIEN-FLAG             PIC X.
           05  ENDT-CARGO-CLASS           PIC X(4).
           05  ENDT-APPROVED-FLAG         PIC X.
           05  ENDT-FILLER          PIC X(21).
