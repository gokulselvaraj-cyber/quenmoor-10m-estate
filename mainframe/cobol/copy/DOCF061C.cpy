      * ==================================================================
      * COPYBOOK : DOCF061C - APAC1FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF061C.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(12).
           05  DOCF-BROKER-REF            PIC X(14).
           05  DOCF-APPROVED-FLAG         PIC X.
           05  DOCF-EFFECTIVE-DATE        PIC 9(8).
           05  DOCF-EFFECTIVE-DATE-R REDEFINES DOCF-EFFECTIVE-DATE.
               10  DOCF-YYYY  PIC 9(4).
               10  DOCF-MM    PIC 99.
               10  DOCF-DD    PIC 99.
           05  DOCF-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCF-LIEN-FLAG             PIC X.
           05  DOCF-CREATED-TS            PIC X(26).
           05  DOCF-COUNTRY-CODE          PIC X(2).
           05  DOCF-QUANTITY              PIC S9(9) COMP.
           05  DOCF-FILLER          PIC X(16).
