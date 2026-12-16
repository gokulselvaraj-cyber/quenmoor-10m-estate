      * ==================================================================
      * COPYBOOK : CERS01CZ - APAC STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS01CZ.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(16).
           05  CERS-PORT-OF-LOADING       PIC X(5).
           05  CERS-EXPIRY-DATE           PIC 9(8).
           05  CERS-EXPIRY-DATE-R REDEFINES CERS-EXPIRY-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-REMARKS               PIC X(120).
           05  CERS-CONTACT-EMAIL         PIC X(80).
           05  CERS-VOYAGE-REF            PIC X(16).
           05  CERS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERS-PERIL-CODE            PIC X(4).
           05  CERS-COUNTRY-CODE          PIC X(2).
           05  CERS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERS-FILLER          PIC X(27).
