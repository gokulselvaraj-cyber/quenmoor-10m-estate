      * ==================================================================
      * COPYBOOK : CONL00EA - LIABILITY CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL00EA.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONTAINER-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(16).
           05  CONL-INSURED-NAME          PIC X(60).
           05  CONL-LIEN-FLAG             PIC X.
           05  CONL-REMARKS               PIC X(120).
           05  CONL-PERIL-CODE            PIC X(4).
           05  CONL-SETTLEMENT-DATE       PIC 9(8).
           05  CONL-SETTLEMENT-DATE-R REDEFINES CONL-SETTLEMENT-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-CURRENCY-CODE         PIC X(3).
           05  CONL-VOYAGE-REF            PIC X(16).
           05  CONL-EFFECTIVE-DATE        PIC 9(8).
           05  CONL-EFFECTIVE-DATE-R REDEFINES CONL-EFFECTIVE-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-STATUS-CODE           PIC X(3).
           05  CONL-EXPIRY-DATE           PIC 9(8).
           05  CONL-EXPIRY-DATE-R REDEFINES CONL-EXPIRY-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-APPROVED-FLAG         PIC X.
           05  CONL-FILLER          PIC X(26).
