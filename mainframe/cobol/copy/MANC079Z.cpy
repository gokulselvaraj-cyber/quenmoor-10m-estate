      * ==================================================================
      * COPYBOOK : MANC079Z - IBERIA1CARGO MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANC079Z.
           05  MANC-REC-TYPE        PIC X(2).
           05  MANC-MANIFEST-NO           PIC X(12).
           05  MANC-CARGO-REF             PIC X(10).
           05  MANC-BROKER-REF            PIC X(14).
           05  MANC-EFFECTIVE-DATE        PIC 9(8).
           05  MANC-EFFECTIVE-DATE-R REDEFINES MANC-EFFECTIVE-DATE.
               10  MANC-YYYY  PIC 9(4).
               10  MANC-MM    PIC 99.
               10  MANC-DD    PIC 99.
           05  MANC-CREATED-BY            PIC X(12).
           05  MANC-VOYAGE-REF            PIC X(16).
           05  MANC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANC-EXPIRY-DATE           PIC 9(8).
           05  MANC-EXPIRY-DATE-R REDEFINES MANC-EXPIRY-DATE.
               10  MANC-YYYY  PIC 9(4).
               10  MANC-MM    PIC 99.
               10  MANC-DD    PIC 99.
           05  MANC-INSURED-NAME          PIC X(60).
           05  MANC-PORT-OF-DISCHARGE     PIC X(5).
           05  MANC-QUANTITY              PIC S9(9) COMP.
           05  MANC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANC-PRIORITY              PIC S9(9) COMP.
           05  MANC-STATUS-CODE           PIC X(3).
           05  MANC-FILLER          PIC X(39).
