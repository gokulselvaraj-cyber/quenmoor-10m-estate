      * ==================================================================
      * COPYBOOK : CERS05SZ - APAC1STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS05SZ.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(12).
           05  CERS-REMARKS               PIC X(120).
           05  CERS-EXPIRY-DATE           PIC 9(8).
           05  CERS-EXPIRY-DATE-R REDEFINES CERS-EXPIRY-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-CURRENCY-CODE         PIC X(3).
           05  CERS-APPROVED-FLAG         PIC X.
           05  CERS-VESSEL-NAME           PIC X(40).
           05  CERS-INSURED-NAME          PIC X(60).
           05  CERS-VOYAGE-REF            PIC X(16).
           05  CERS-FILLER          PIC X(27).
