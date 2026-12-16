      * ==================================================================
      * COPYBOOK : ADJO0242 - AMER OFFSHORE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJO0242.
           05  ADJO-REC-TYPE        PIC X(2).
           05  ADJO-ADJUSTER-NO           PIC X(12).
           05  ADJO-OFFSHORE-REF          PIC X(12).
           05  ADJO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJO-COUNTRY-CODE          PIC X(2).
           05  ADJO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJO-REMARKS               PIC X(120).
           05  ADJO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJO-CURRENCY-CODE         PIC X(3).
           05  ADJO-UPDATED-TS            PIC X(26).
           05  ADJO-PERIL-CODE            PIC X(4).
           05  ADJO-VOYAGE-REF            PIC X(16).
           05  ADJO-TREATY-REF            PIC X(12).
           05  ADJO-FILLER          PIC X(18).
