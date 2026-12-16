      * ==================================================================
      * COPYBOOK : CERO028N - NORDIC OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO028N.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(16).
           05  CERO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERO-EFFECTIVE-DATE        PIC 9(8).
           05  CERO-EFFECTIVE-DATE-R REDEFINES CERO-EFFECTIVE-DATE.
               10  CERO-YYYY  PIC 9(4).
               10  CERO-MM    PIC 99.
               10  CERO-DD    PIC 99.
           05  CERO-LIEN-FLAG             PIC X.
           05  CERO-COUNTRY-CODE          PIC X(2).
           05  CERO-REMARKS               PIC X(120).
           05  CERO-CONTACT-EMAIL         PIC X(80).
           05  CERO-SURVEYOR-REF          PIC X(12).
           05  CERO-STATUS-CODE           PIC X(3).
           05  CERO-EXPIRY-DATE           PIC 9(8).
           05  CERO-EXPIRY-DATE-R REDEFINES CERO-EXPIRY-DATE.
               10  CERO-YYYY  PIC 9(4).
               10  CERO-MM    PIC 99.
               10  CERO-DD    PIC 99.
           05  CERO-FILLER          PIC X(39).
