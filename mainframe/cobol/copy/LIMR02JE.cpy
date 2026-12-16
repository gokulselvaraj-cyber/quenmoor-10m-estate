      * ==================================================================
      * COPYBOOK : LIMR02JE - NORDIC REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR02JE.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(10).
           05  LIMR-VOYAGE-REF            PIC X(16).
           05  LIMR-REMARKS               PIC X(120).
           05  LIMR-LIEN-FLAG             PIC X.
           05  LIMR-CARGO-CLASS           PIC X(4).
           05  LIMR-COUNTRY-CODE          PIC X(2).
           05  LIMR-CREATED-TS            PIC X(26).
           05  LIMR-CONTACT-EMAIL         PIC X(80).
           05  LIMR-EXPIRY-DATE           PIC 9(8).
           05  LIMR-EXPIRY-DATE-R REDEFINES LIMR-EXPIRY-DATE.
               10  LIMR-YYYY  PIC 9(4).
               10  LIMR-MM    PIC 99.
               10  LIMR-DD    PIC 99.
           05  LIMR-FILLER          PIC X(18).
