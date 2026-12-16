      * ==================================================================
      * COPYBOOK : ADJO0382 - IBERIA OFFSHORE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJO0382.
           05  ADJO-REC-TYPE        PIC X(2).
           05  ADJO-ADJUSTER-NO           PIC X(12).
           05  ADJO-OFFSHORE-REF          PIC X(12).
           05  ADJO-CARGO-CLASS           PIC X(4).
           05  ADJO-COUNTRY-CODE          PIC X(2).
           05  ADJO-QUANTITY              PIC S9(9) COMP.
           05  ADJO-VOYAGE-REF            PIC X(16).
           05  ADJO-PERIL-CODE            PIC X(4).
           05  ADJO-TREATY-REF            PIC X(12).
           05  ADJO-STATUS-CODE           PIC X(3).
           05  ADJO-EFFECTIVE-DATE        PIC 9(8).
           05  ADJO-EFFECTIVE-DATE-R REDEFINES ADJO-EFFECTIVE-DATE.
               10  ADJO-YYYY  PIC 9(4).
               10  ADJO-MM    PIC 99.
               10  ADJO-DD    PIC 99.
           05  ADJO-INSURED-NAME          PIC X(60).
           05  ADJO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJO-PORT-OF-LOADING       PIC X(5).
           05  ADJO-FILLER          PIC X(18).
