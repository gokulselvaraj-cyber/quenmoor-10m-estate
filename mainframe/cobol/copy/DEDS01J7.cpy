      * ==================================================================
      * COPYBOOK : DEDS01J7 - APAC STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS01J7.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(12).
           05  DEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDS-SURVEYOR-REF          PIC X(12).
           05  DEDS-STATUS-CODE           PIC X(3).
           05  DEDS-PRIORITY              PIC S9(9) COMP.
           05  DEDS-CREATED-TS            PIC X(26).
           05  DEDS-UPDATED-TS            PIC X(26).
           05  DEDS-EFFECTIVE-DATE        PIC 9(8).
           05  DEDS-EFFECTIVE-DATE-R REDEFINES DEDS-EFFECTIVE-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-CONTACT-EMAIL         PIC X(80).
           05  DEDS-EXPIRY-DATE           PIC 9(8).
           05  DEDS-EXPIRY-DATE-R REDEFINES DEDS-EXPIRY-DATE.
               10  DEDS-YYYY  PIC 9(4).
               10  DEDS-MM    PIC 99.
               10  DEDS-DD    PIC 99.
           05  DEDS-REMARKS               PIC X(120).
           05  DEDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDS-FILLER          PIC X(35).
