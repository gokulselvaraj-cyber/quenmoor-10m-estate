      * ==================================================================
      * COPYBOOK : CERC01QB - AMER CARGO CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERC01QB.
           05  CERC-REC-TYPE        PIC X(2).
           05  CERC-CERTIFICATE-NO        PIC X(12).
           05  CERC-CARGO-REF             PIC X(12).
           05  CERC-CURRENCY-CODE         PIC X(3).
           05  CERC-CONTACT-EMAIL         PIC X(80).
           05  CERC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERC-INSURED-NAME          PIC X(60).
           05  CERC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERC-TREATY-REF            PIC X(12).
           05  CERC-EXPIRY-DATE           PIC 9(8).
           05  CERC-EXPIRY-DATE-R REDEFINES CERC-EXPIRY-DATE.
               10  CERC-YYYY  PIC 9(4).
               10  CERC-MM    PIC 99.
               10  CERC-DD    PIC 99.
           05  CERC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERC-PORT-OF-DISCHARGE     PIC X(5).
           05  CERC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERC-FILLER          PIC X(27).
