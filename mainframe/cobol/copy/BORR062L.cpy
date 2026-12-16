      * ==================================================================
      * COPYBOOK : BORR062L - APAC1REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR062L.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(12).
           05  BORR-EFFECTIVE-DATE        PIC 9(8).
           05  BORR-EFFECTIVE-DATE-R REDEFINES BORR-EFFECTIVE-DATE.
               10  BORR-YYYY  PIC 9(4).
               10  BORR-MM    PIC 99.
               10  BORR-DD    PIC 99.
           05  BORR-QUANTITY              PIC S9(9) COMP.
           05  BORR-COUNTRY-CODE          PIC X(2).
           05  BORR-VESSEL-NAME           PIC X(40).
           05  BORR-REMARKS               PIC X(120).
           05  BORR-CANCELLED-FLAG        PIC X.
           05  BORR-STATUS-CODE           PIC X(3).
           05  BORR-PORT-OF-LOADING       PIC X(5).
           05  BORR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORR-FILLER          PIC X(37).
