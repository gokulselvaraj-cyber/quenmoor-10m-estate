      * ==================================================================
      * COPYBOOK : INSP067R - AMER1PROJECT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP067R.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSURED-NO            PIC X(12).
           05  INSP-PROJECT-REF           PIC X(12).
           05  INSP-LIEN-FLAG             PIC X.
           05  INSP-SETTLEMENT-DATE       PIC 9(8).
           05  INSP-SETTLEMENT-DATE-R REDEFINES INSP-SETTLEMENT-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-VOYAGE-REF            PIC X(16).
           05  INSP-CURRENCY-CODE         PIC X(3).
           05  INSP-UPDATED-TS            PIC X(26).
           05  INSP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-TREATY-REF            PIC X(12).
           05  INSP-PORT-OF-LOADING       PIC X(5).
           05  INSP-EXPIRY-DATE           PIC 9(8).
           05  INSP-EXPIRY-DATE-R REDEFINES INSP-EXPIRY-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-CARGO-CLASS           PIC X(4).
           05  INSP-PORT-OF-DISCHARGE     PIC X(5).
           05  INSP-EFFECTIVE-DATE        PIC 9(8).
           05  INSP-EFFECTIVE-DATE-R REDEFINES INSP-EFFECTIVE-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-FILLER          PIC X(31).
