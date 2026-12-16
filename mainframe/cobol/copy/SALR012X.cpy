      * ==================================================================
      * COPYBOOK : SALR012X - EMEA REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR012X.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(16).
           05  SALR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALR-CREATED-TS            PIC X(26).
           05  SALR-VESSEL-NAME           PIC X(40).
           05  SALR-STATUS-CODE           PIC X(3).
           05  SALR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALR-CURRENCY-CODE         PIC X(3).
           05  SALR-EFFECTIVE-DATE        PIC 9(8).
           05  SALR-EFFECTIVE-DATE-R REDEFINES SALR-EFFECTIVE-DATE.
               10  SALR-YYYY  PIC 9(4).
               10  SALR-MM    PIC 99.
               10  SALR-DD    PIC 99.
           05  SALR-COUNTRY-CODE          PIC X(2).
           05  SALR-SURVEYOR-REF          PIC X(12).
           05  SALR-LIEN-FLAG             PIC X.
           05  SALR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALR-CARGO-CLASS           PIC X(4).
           05  SALR-FILLER          PIC X(25).
