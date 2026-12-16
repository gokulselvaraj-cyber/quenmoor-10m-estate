      * ==================================================================
      * COPYBOOK : DOCL01EO - APAC LIABILITY DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCL01EO.
           05  DOCL-REC-TYPE        PIC X(2).
           05  DOCL-DOCUMENT-NO           PIC X(12).
           05  DOCL-LIABILITY-REF         PIC X(10).
           05  DOCL-LIEN-FLAG             PIC X.
           05  DOCL-COUNTRY-CODE          PIC X(2).
           05  DOCL-BROKER-REF            PIC X(14).
           05  DOCL-QUANTITY              PIC S9(9) COMP.
           05  DOCL-CREATED-TS            PIC X(26).
           05  DOCL-CARGO-CLASS           PIC X(4).
           05  DOCL-PRIORITY              PIC S9(9) COMP.
           05  DOCL-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCL-EFFECTIVE-DATE        PIC 9(8).
           05  DOCL-EFFECTIVE-DATE-R REDEFINES DOCL-EFFECTIVE-DATE.
               10  DOCL-YYYY  PIC 9(4).
               10  DOCL-MM    PIC 99.
               10  DOCL-DD    PIC 99.
           05  DOCL-FILLER          PIC X(16).
