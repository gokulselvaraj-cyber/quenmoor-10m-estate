      * ==================================================================
      * COPYBOOK : EXCR01H1 - APAC REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR01H1.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCR-EFFECTIVE-DATE        PIC 9(8).
           05  EXCR-EFFECTIVE-DATE-R REDEFINES EXCR-EFFECTIVE-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-REMARKS               PIC X(120).
           05  EXCR-PERIL-CODE            PIC X(4).
           05  EXCR-CREATED-BY            PIC X(12).
           05  EXCR-CURRENCY-CODE         PIC X(3).
           05  EXCR-EXPIRY-DATE           PIC 9(8).
           05  EXCR-EXPIRY-DATE-R REDEFINES EXCR-EXPIRY-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-TREATY-REF            PIC X(12).
           05  EXCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCR-STATUS-CODE           PIC X(3).
           05  EXCR-FILLER          PIC X(29).
