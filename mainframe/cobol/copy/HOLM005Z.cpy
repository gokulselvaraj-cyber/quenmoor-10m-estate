      * ==================================================================
      * COPYBOOK : HOLM005Z - MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM005Z.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(16).
           05  HOLM-PERIL-CODE            PIC X(4).
           05  HOLM-SURVEYOR-REF          PIC X(12).
           05  HOLM-CANCELLED-FLAG        PIC X.
           05  HOLM-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLM-SETTLEMENT-DATE       PIC 9(8).
           05  HOLM-SETTLEMENT-DATE-R REDEFINES HOLM-SETTLEMENT-DATE.
               10  HOLM-YYYY  PIC 9(4).
               10  HOLM-MM    PIC 99.
               10  HOLM-DD    PIC 99.
           05  HOLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLM-CREATED-BY            PIC X(12).
           05  HOLM-EXPIRY-DATE           PIC 9(8).
           05  HOLM-EXPIRY-DATE-R REDEFINES HOLM-EXPIRY-DATE.
               10  HOLM-YYYY  PIC 9(4).
               10  HOLM-MM    PIC 99.
               10  HOLM-DD    PIC 99.
           05  HOLM-EFFECTIVE-DATE        PIC 9(8).
           05  HOLM-EFFECTIVE-DATE-R REDEFINES HOLM-EFFECTIVE-DATE.
               10  HOLM-YYYY  PIC 9(4).
               10  HOLM-MM    PIC 99.
               10  HOLM-DD    PIC 99.
           05  HOLM-TREATY-REF            PIC X(12).
           05  HOLM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLM-FILLER          PIC X(39).
