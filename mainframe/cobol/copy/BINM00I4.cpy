      * ==================================================================
      * COPYBOOK : BINM00I4 - MARINE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINM00I4.
           05  BINM-REC-TYPE        PIC X(2).
           05  BINM-BINDER-NO             PIC X(12).
           05  BINM-MARINE-REF            PIC X(10).
           05  BINM-COUNTRY-CODE          PIC X(2).
           05  BINM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINM-BROKER-REF            PIC X(14).
           05  BINM-LIEN-FLAG             PIC X.
           05  BINM-EXPIRY-DATE           PIC 9(8).
           05  BINM-EXPIRY-DATE-R REDEFINES BINM-EXPIRY-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-VESSEL-NAME           PIC X(40).
           05  BINM-INSURED-NAME          PIC X(60).
           05  BINM-REMARKS               PIC X(120).
           05  BINM-CARGO-CLASS           PIC X(4).
           05  BINM-PORT-OF-LOADING       PIC X(5).
           05  BINM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINM-EFFECTIVE-DATE        PIC 9(8).
           05  BINM-EFFECTIVE-DATE-R REDEFINES BINM-EFFECTIVE-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-FILLER          PIC X(20).
