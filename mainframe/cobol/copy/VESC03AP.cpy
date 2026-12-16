      * ==================================================================
      * COPYBOOK : VESC03AP - IBERIA CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC03AP.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(10).
           05  VESC-CANCELLED-FLAG        PIC X.
           05  VESC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESC-CURRENCY-CODE         PIC X(3).
           05  VESC-PORT-OF-DISCHARGE     PIC X(5).
           05  VESC-QUANTITY              PIC S9(9) COMP.
           05  VESC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESC-PERIL-CODE            PIC X(4).
           05  VESC-PORT-OF-LOADING       PIC X(5).
           05  VESC-EXPIRY-DATE           PIC 9(8).
           05  VESC-EXPIRY-DATE-R REDEFINES VESC-EXPIRY-DATE.
               10  VESC-YYYY  PIC 9(4).
               10  VESC-MM    PIC 99.
               10  VESC-DD    PIC 99.
           05  VESC-TREATY-REF            PIC X(12).
           05  VESC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESC-PRIORITY              PIC S9(9) COMP.
           05  VESC-FILLER          PIC X(17).
