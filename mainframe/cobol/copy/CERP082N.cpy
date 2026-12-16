      * ==================================================================
      * COPYBOOK : CERP082N - GULF1PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP082N.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(12).
           05  CERP-CREATED-TS            PIC X(26).
           05  CERP-EXPIRY-DATE           PIC 9(8).
           05  CERP-EXPIRY-DATE-R REDEFINES CERP-EXPIRY-DATE.
               10  CERP-YYYY  PIC 9(4).
               10  CERP-MM    PIC 99.
               10  CERP-DD    PIC 99.
           05  CERP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERP-LIEN-FLAG             PIC X.
           05  CERP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERP-COUNTRY-CODE          PIC X(2).
           05  CERP-LINE-COUNT            PIC S9(9) COMP.
           05  CERP-FILLER          PIC X(39).
