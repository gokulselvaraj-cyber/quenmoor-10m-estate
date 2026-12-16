      * ==================================================================
      * COPYBOOK : HOLS02HB - NORDIC STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS02HB.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(12).
           05  HOLS-REMARKS               PIC X(120).
           05  HOLS-PORT-OF-LOADING       PIC X(5).
           05  HOLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLS-SURVEYOR-REF          PIC X(12).
           05  HOLS-EXPIRY-DATE           PIC 9(8).
           05  HOLS-EXPIRY-DATE-R REDEFINES HOLS-EXPIRY-DATE.
               10  HOLS-YYYY  PIC 9(4).
               10  HOLS-MM    PIC 99.
               10  HOLS-DD    PIC 99.
           05  HOLS-PERIL-CODE            PIC X(4).
           05  HOLS-FILLER          PIC X(39).
