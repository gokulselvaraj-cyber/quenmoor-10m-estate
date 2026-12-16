      * ==================================================================
      * COPYBOOK : EXCR04PR - LEVANT REINSURANCE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR04PR.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCESS-NO             PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCR-COUNTRY-CODE          PIC X(2).
           05  EXCR-CARGO-CLASS           PIC X(4).
           05  EXCR-EFFECTIVE-DATE        PIC 9(8).
           05  EXCR-EFFECTIVE-DATE-R REDEFINES EXCR-EFFECTIVE-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-UPDATED-TS            PIC X(26).
           05  EXCR-INSURED-NAME          PIC X(60).
           05  EXCR-LIEN-FLAG             PIC X.
           05  EXCR-REMARKS               PIC X(120).
           05  EXCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCR-FILLER          PIC X(31).
