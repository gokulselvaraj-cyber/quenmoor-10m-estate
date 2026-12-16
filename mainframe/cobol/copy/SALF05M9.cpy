      * ==================================================================
      * COPYBOOK : SALF05M9 - APAC1FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF05M9.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(16).
           05  SALF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALF-PERIL-CODE            PIC X(4).
           05  SALF-COUNTRY-CODE          PIC X(2).
           05  SALF-CONTACT-EMAIL         PIC X(80).
           05  SALF-TREATY-REF            PIC X(12).
           05  SALF-CARGO-CLASS           PIC X(4).
           05  SALF-REMARKS               PIC X(120).
           05  SALF-VOYAGE-REF            PIC X(16).
           05  SALF-FILLER          PIC X(25).
