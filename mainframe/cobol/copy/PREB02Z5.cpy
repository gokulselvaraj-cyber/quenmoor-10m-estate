      * ==================================================================
      * COPYBOOK : PREB02Z5 - IBERIA BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB02Z5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(16).
           05  PREB-LINE-COUNT            PIC S9(9) COMP.
           05  PREB-EXPIRY-DATE           PIC 9(8).
           05  PREB-EXPIRY-DATE-R REDEFINES PREB-EXPIRY-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-LIEN-FLAG             PIC X.
           05  PREB-TREATY-REF            PIC X(12).
           05  PREB-CARGO-CLASS           PIC X(4).
           05  PREB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREB-PORT-OF-LOADING       PIC X(5).
           05  PREB-CANCELLED-FLAG        PIC X.
           05  PREB-INSURED-NAME          PIC X(60).
           05  PREB-CURRENCY-CODE         PIC X(3).
           05  PREB-SURVEYOR-REF          PIC X(12).
           05  PREB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREB-FILLER          PIC X(33).
