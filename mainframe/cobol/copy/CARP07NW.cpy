      * ==================================================================
      * COPYBOOK : CARP07NW - IBERIA1PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP07NW.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(12).
           05  CARP-CANCELLED-FLAG        PIC X.
           05  CARP-CREATED-BY            PIC X(12).
           05  CARP-CREATED-TS            PIC X(26).
           05  CARP-REMARKS               PIC X(120).
           05  CARP-INSURED-NAME          PIC X(60).
           05  CARP-BROKER-REF            PIC X(14).
           05  CARP-EFFECTIVE-DATE        PIC 9(8).
           05  CARP-EFFECTIVE-DATE-R REDEFINES CARP-EFFECTIVE-DATE.
               10  CARP-YYYY  PIC 9(4).
               10  CARP-MM    PIC 99.
               10  CARP-DD    PIC 99.
           05  CARP-EXPIRY-DATE           PIC 9(8).
           05  CARP-EXPIRY-DATE-R REDEFINES CARP-EXPIRY-DATE.
               10  CARP-YYYY  PIC 9(4).
               10  CARP-MM    PIC 99.
               10  CARP-DD    PIC 99.
           05  CARP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARP-PORT-OF-LOADING       PIC X(5).
           05  CARP-PRIORITY              PIC S9(9) COMP.
           05  CARP-FILLER          PIC X(36).
