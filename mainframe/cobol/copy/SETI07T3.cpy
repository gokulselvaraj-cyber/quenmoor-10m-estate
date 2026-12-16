      * ==================================================================
      * COPYBOOK : SETI07T3 - GULF1INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI07T3.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(16).
           05  SETI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETI-SETTLEMENT-DATE       PIC 9(8).
           05  SETI-SETTLEMENT-DATE-R REDEFINES SETI-SETTLEMENT-DATE.
               10  SETI-YYYY  PIC 9(4).
               10  SETI-MM    PIC 99.
               10  SETI-DD    PIC 99.
           05  SETI-EXPIRY-DATE           PIC 9(8).
           05  SETI-EXPIRY-DATE-R REDEFINES SETI-EXPIRY-DATE.
               10  SETI-YYYY  PIC 9(4).
               10  SETI-MM    PIC 99.
               10  SETI-DD    PIC 99.
           05  SETI-CONTACT-EMAIL         PIC X(80).
           05  SETI-PERIL-CODE            PIC X(4).
           05  SETI-REMARKS               PIC X(120).
           05  SETI-EFFECTIVE-DATE        PIC 9(8).
           05  SETI-EFFECTIVE-DATE-R REDEFINES SETI-EFFECTIVE-DATE.
               10  SETI-YYYY  PIC 9(4).
               10  SETI-MM    PIC 99.
               10  SETI-DD    PIC 99.
           05  SETI-CARGO-CLASS           PIC X(4).
           05  SETI-VOYAGE-REF            PIC X(16).
           05  SETI-STATUS-CODE           PIC X(3).
           05  SETI-FILLER          PIC X(31).
