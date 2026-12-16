      * ==================================================================
      * COPYBOOK : CERC02AB - NORDIC CARGO CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERC02AB.
           05  CERC-REC-TYPE        PIC X(2).
           05  CERC-CERTIFICATE-NO        PIC X(12).
           05  CERC-CARGO-REF             PIC X(12).
           05  CERC-VESSEL-NAME           PIC X(40).
           05  CERC-SURVEYOR-REF          PIC X(12).
           05  CERC-PORT-OF-LOADING       PIC X(5).
           05  CERC-SETTLEMENT-DATE       PIC 9(8).
           05  CERC-SETTLEMENT-DATE-R REDEFINES CERC-SETTLEMENT-DATE.
               10  CERC-YYYY  PIC 9(4).
               10  CERC-MM    PIC 99.
               10  CERC-DD    PIC 99.
           05  CERC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERC-APPROVED-FLAG         PIC X.
           05  CERC-LIEN-FLAG             PIC X.
           05  CERC-EXPIRY-DATE           PIC 9(8).
           05  CERC-EXPIRY-DATE-R REDEFINES CERC-EXPIRY-DATE.
               10  CERC-YYYY  PIC 9(4).
               10  CERC-MM    PIC 99.
               10  CERC-DD    PIC 99.
           05  CERC-FILLER          PIC X(27).
