      * ==================================================================
      * COPYBOOK : DOCH01QC - AMER HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH01QC.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(10).
           05  DOCH-PERIL-CODE            PIC X(4).
           05  DOCH-APPROVED-FLAG         PIC X.
           05  DOCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCH-EFFECTIVE-DATE        PIC 9(8).
           05  DOCH-EFFECTIVE-DATE-R REDEFINES DOCH-EFFECTIVE-DATE.
               10  DOCH-YYYY  PIC 9(4).
               10  DOCH-MM    PIC 99.
               10  DOCH-DD    PIC 99.
           05  DOCH-VOYAGE-REF            PIC X(16).
           05  DOCH-INSURED-NAME          PIC X(60).
           05  DOCH-SURVEYOR-REF          PIC X(12).
           05  DOCH-CURRENCY-CODE         PIC X(3).
           05  DOCH-EXPIRY-DATE           PIC 9(8).
           05  DOCH-EXPIRY-DATE-R REDEFINES DOCH-EXPIRY-DATE.
               10  DOCH-YYYY  PIC 9(4).
               10  DOCH-MM    PIC 99.
               10  DOCH-DD    PIC 99.
           05  DOCH-PORT-OF-LOADING       PIC X(5).
           05  DOCH-FILLER          PIC X(28).
