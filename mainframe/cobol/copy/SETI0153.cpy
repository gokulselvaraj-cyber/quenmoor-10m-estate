      * ==================================================================
      * COPYBOOK : SETI0153 - APAC INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI0153.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(16).
           05  SETI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETI-EXPIRY-DATE           PIC 9(8).
           05  SETI-EXPIRY-DATE-R REDEFINES SETI-EXPIRY-DATE.
               10  SETI-YYYY  PIC 9(4).
               10  SETI-MM    PIC 99.
               10  SETI-DD    PIC 99.
           05  SETI-TREATY-REF            PIC X(12).
           05  SETI-REMARKS               PIC X(120).
           05  SETI-CURRENCY-CODE         PIC X(3).
           05  SETI-COUNTRY-CODE          PIC X(2).
           05  SETI-CONTACT-EMAIL         PIC X(80).
           05  SETI-PERIL-CODE            PIC X(4).
           05  SETI-VOYAGE-REF            PIC X(16).
           05  SETI-BROKER-REF            PIC X(14).
           05  SETI-FILLER          PIC X(31).
