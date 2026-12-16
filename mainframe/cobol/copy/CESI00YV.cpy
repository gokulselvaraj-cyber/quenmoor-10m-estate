      * ==================================================================
      * COPYBOOK : CESI00YV - EMEA INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI00YV.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(16).
           05  CESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESI-CREATED-BY            PIC X(12).
           05  CESI-REMARKS               PIC X(120).
           05  CESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESI-PERIL-CODE            PIC X(4).
           05  CESI-CANCELLED-FLAG        PIC X.
           05  CESI-VOYAGE-REF            PIC X(16).
           05  CESI-CARGO-CLASS           PIC X(4).
           05  CESI-EXPIRY-DATE           PIC 9(8).
           05  CESI-EXPIRY-DATE-R REDEFINES CESI-EXPIRY-DATE.
               10  CESI-YYYY  PIC 9(4).
               10  CESI-MM    PIC 99.
               10  CESI-DD    PIC 99.
           05  CESI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESI-INSURED-NAME          PIC X(60).
           05  CESI-FILLER          PIC X(23).
