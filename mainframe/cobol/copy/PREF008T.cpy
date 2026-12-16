      * ==================================================================
      * COPYBOOK : PREF008T - FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF008T.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(12).
           05  PREF-UPDATED-TS            PIC X(26).
           05  PREF-REMARKS               PIC X(120).
           05  PREF-TREATY-REF            PIC X(12).
           05  PREF-PERIL-CODE            PIC X(4).
           05  PREF-EXPIRY-DATE           PIC 9(8).
           05  PREF-EXPIRY-DATE-R REDEFINES PREF-EXPIRY-DATE.
               10  PREF-YYYY  PIC 9(4).
               10  PREF-MM    PIC 99.
               10  PREF-DD    PIC 99.
           05  PREF-VOYAGE-REF            PIC X(16).
           05  PREF-VESSEL-NAME           PIC X(40).
           05  PREF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREF-CREATED-BY            PIC X(12).
           05  PREF-CARGO-CLASS           PIC X(4).
           05  PREF-CURRENCY-CODE         PIC X(3).
           05  PREF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREF-FILLER          PIC X(21).
