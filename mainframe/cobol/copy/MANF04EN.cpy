      * ==================================================================
      * COPYBOOK : MANF04EN - BALTIC FLEET MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANF04EN.
           05  MANF-REC-TYPE        PIC X(2).
           05  MANF-MANIFEST-NO           PIC X(12).
           05  MANF-FLEET-REF             PIC X(10).
           05  MANF-REMARKS               PIC X(120).
           05  MANF-CARGO-CLASS           PIC X(4).
           05  MANF-CREATED-BY            PIC X(12).
           05  MANF-PERIL-CODE            PIC X(4).
           05  MANF-TREATY-REF            PIC X(12).
           05  MANF-SURVEYOR-REF          PIC X(12).
           05  MANF-EXPIRY-DATE           PIC 9(8).
           05  MANF-EXPIRY-DATE-R REDEFINES MANF-EXPIRY-DATE.
               10  MANF-YYYY  PIC 9(4).
               10  MANF-MM    PIC 99.
               10  MANF-DD    PIC 99.
           05  MANF-VOYAGE-REF            PIC X(16).
           05  MANF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANF-COUNTRY-CODE          PIC X(2).
           05  MANF-FILLER          PIC X(39).
