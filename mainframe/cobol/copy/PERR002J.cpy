      * ==================================================================
      * COPYBOOK : PERR002J - REINSURANCE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERR002J.
           05  PERR-REC-TYPE        PIC X(2).
           05  PERR-PERIL-NO              PIC X(12).
           05  PERR-REINSURANCE-REF       PIC X(12).
           05  PERR-VOYAGE-REF            PIC X(16).
           05  PERR-EXPIRY-DATE           PIC 9(8).
           05  PERR-EXPIRY-DATE-R REDEFINES PERR-EXPIRY-DATE.
               10  PERR-YYYY  PIC 9(4).
               10  PERR-MM    PIC 99.
               10  PERR-DD    PIC 99.
           05  PERR-VESSEL-NAME           PIC X(40).
           05  PERR-APPROVED-FLAG         PIC X.
           05  PERR-UPDATED-TS            PIC X(26).
           05  PERR-EFFECTIVE-DATE        PIC 9(8).
           05  PERR-EFFECTIVE-DATE-R REDEFINES PERR-EFFECTIVE-DATE.
               10  PERR-YYYY  PIC 9(4).
               10  PERR-MM    PIC 99.
               10  PERR-DD    PIC 99.
           05  PERR-PRIORITY              PIC S9(9) COMP.
           05  PERR-FILLER          PIC X(35).
