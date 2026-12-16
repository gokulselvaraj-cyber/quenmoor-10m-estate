      * ==================================================================
      * COPYBOOK : CERR023N - AMER REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR023N.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(16).
           05  CERR-LIEN-FLAG             PIC X.
           05  CERR-COUNTRY-CODE          PIC X(2).
           05  CERR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERR-EFFECTIVE-DATE        PIC 9(8).
           05  CERR-EFFECTIVE-DATE-R REDEFINES CERR-EFFECTIVE-DATE.
               10  CERR-YYYY  PIC 9(4).
               10  CERR-MM    PIC 99.
               10  CERR-DD    PIC 99.
           05  CERR-EXPIRY-DATE           PIC 9(8).
           05  CERR-EXPIRY-DATE-R REDEFINES CERR-EXPIRY-DATE.
               10  CERR-YYYY  PIC 9(4).
               10  CERR-MM    PIC 99.
               10  CERR-DD    PIC 99.
           05  CERR-SURVEYOR-REF          PIC X(12).
           05  CERR-FILLER          PIC X(27).
