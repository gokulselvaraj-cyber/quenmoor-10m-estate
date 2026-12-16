      * ==================================================================
      * COPYBOOK : SURM0254 - AMER MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM0254.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(12).
           05  SURM-PORT-OF-LOADING       PIC X(5).
           05  SURM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURM-INSURED-NAME          PIC X(60).
           05  SURM-CURRENCY-CODE         PIC X(3).
           05  SURM-EFFECTIVE-DATE        PIC 9(8).
           05  SURM-EFFECTIVE-DATE-R REDEFINES SURM-EFFECTIVE-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-PERIL-CODE            PIC X(4).
           05  SURM-QUANTITY              PIC S9(9) COMP.
           05  SURM-SURVEYOR-REF          PIC X(12).
           05  SURM-APPROVED-FLAG         PIC X.
           05  SURM-BROKER-REF            PIC X(14).
           05  SURM-CARGO-CLASS           PIC X(4).
           05  SURM-EXPIRY-DATE           PIC 9(8).
           05  SURM-EXPIRY-DATE-R REDEFINES SURM-EXPIRY-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-FILLER          PIC X(32).
