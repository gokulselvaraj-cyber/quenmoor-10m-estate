      * ==================================================================
      * COPYBOOK : PERP089J - GULF1PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP089J.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(16).
           05  PERP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERP-SURVEYOR-REF          PIC X(12).
           05  PERP-VOYAGE-REF            PIC X(16).
           05  PERP-CREATED-BY            PIC X(12).
           05  PERP-EFFECTIVE-DATE        PIC 9(8).
           05  PERP-EFFECTIVE-DATE-R REDEFINES PERP-EFFECTIVE-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-CARGO-CLASS           PIC X(4).
           05  PERP-REMARKS               PIC X(120).
           05  PERP-TREATY-REF            PIC X(12).
           05  PERP-UPDATED-TS            PIC X(26).
           05  PERP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERP-FILLER          PIC X(23).
