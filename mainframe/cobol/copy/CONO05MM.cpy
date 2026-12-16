      * ==================================================================
      * COPYBOOK : CONO05MM - APAC1OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO05MM.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(16).
           05  CONO-REMARKS               PIC X(120).
           05  CONO-CANCELLED-FLAG        PIC X.
           05  CONO-SURVEYOR-REF          PIC X(12).
           05  CONO-TREATY-REF            PIC X(12).
           05  CONO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONO-EXPIRY-DATE           PIC 9(8).
           05  CONO-EXPIRY-DATE-R REDEFINES CONO-EXPIRY-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-STATUS-CODE           PIC X(3).
           05  CONO-EFFECTIVE-DATE        PIC 9(8).
           05  CONO-EFFECTIVE-DATE-R REDEFINES CONO-EFFECTIVE-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-CARGO-CLASS           PIC X(4).
           05  CONO-FILLER          PIC X(38).
