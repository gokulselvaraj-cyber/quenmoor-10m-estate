      * ==================================================================
      * COPYBOOK : EXCR0491 - BALTIC REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR0491.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(12).
           05  EXCR-PORT-OF-LOADING       PIC X(5).
           05  EXCR-EXPIRY-DATE           PIC 9(8).
           05  EXCR-EXPIRY-DATE-R REDEFINES EXCR-EXPIRY-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-TREATY-REF            PIC X(12).
           05  EXCR-INSURED-NAME          PIC X(60).
           05  EXCR-CARGO-CLASS           PIC X(4).
           05  EXCR-COUNTRY-CODE          PIC X(2).
           05  EXCR-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCR-STATUS-CODE           PIC X(3).
           05  EXCR-CREATED-BY            PIC X(12).
           05  EXCR-SURVEYOR-REF          PIC X(12).
           05  EXCR-FILLER          PIC X(29).
