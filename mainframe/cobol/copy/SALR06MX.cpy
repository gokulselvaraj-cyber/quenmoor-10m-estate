      * ==================================================================
      * COPYBOOK : SALR06MX - AMER1REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR06MX.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(12).
           05  SALR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALR-CREATED-TS            PIC X(26).
           05  SALR-CANCELLED-FLAG        PIC X.
           05  SALR-EXPIRY-DATE           PIC 9(8).
           05  SALR-EXPIRY-DATE-R REDEFINES SALR-EXPIRY-DATE.
               10  SALR-YYYY  PIC 9(4).
               10  SALR-MM    PIC 99.
               10  SALR-DD    PIC 99.
           05  SALR-LINE-COUNT            PIC S9(9) COMP.
           05  SALR-PERIL-CODE            PIC X(4).
           05  SALR-LIEN-FLAG             PIC X.
           05  SALR-COUNTRY-CODE          PIC X(2).
           05  SALR-FILLER          PIC X(25).
