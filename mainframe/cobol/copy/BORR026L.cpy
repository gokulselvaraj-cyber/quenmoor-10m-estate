      * ==================================================================
      * COPYBOOK : BORR026L - AMER REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR026L.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(16).
           05  BORR-PORT-OF-DISCHARGE     PIC X(5).
           05  BORR-COUNTRY-CODE          PIC X(2).
           05  BORR-PRIORITY              PIC S9(9) COMP.
           05  BORR-TREATY-REF            PIC X(12).
           05  BORR-CURRENCY-CODE         PIC X(3).
           05  BORR-EXPIRY-DATE           PIC 9(8).
           05  BORR-EXPIRY-DATE-R REDEFINES BORR-EXPIRY-DATE.
               10  BORR-YYYY  PIC 9(4).
               10  BORR-MM    PIC 99.
               10  BORR-DD    PIC 99.
           05  BORR-EFFECTIVE-DATE        PIC 9(8).
           05  BORR-EFFECTIVE-DATE-R REDEFINES BORR-EFFECTIVE-DATE.
               10  BORR-YYYY  PIC 9(4).
               10  BORR-MM    PIC 99.
               10  BORR-DD    PIC 99.
           05  BORR-FILLER          PIC X(37).
