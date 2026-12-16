      * ==================================================================
      * COPYBOOK : ACCC018M - APAC CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC018M.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(16).
           05  ACCC-CONTACT-EMAIL         PIC X(80).
           05  ACCC-REMARKS               PIC X(120).
           05  ACCC-CREATED-TS            PIC X(26).
           05  ACCC-VESSEL-NAME           PIC X(40).
           05  ACCC-COUNTRY-CODE          PIC X(2).
           05  ACCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCC-VOYAGE-REF            PIC X(16).
           05  ACCC-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCC-EXPIRY-DATE           PIC 9(8).
           05  ACCC-EXPIRY-DATE-R REDEFINES ACCC-EXPIRY-DATE.
               10  ACCC-YYYY  PIC 9(4).
               10  ACCC-MM    PIC 99.
               10  ACCC-DD    PIC 99.
           05  ACCC-CARGO-CLASS           PIC X(4).
           05  ACCC-FILLER          PIC X(38).
