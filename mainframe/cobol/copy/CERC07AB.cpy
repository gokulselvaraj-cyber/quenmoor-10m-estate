      * ==================================================================
      * COPYBOOK : CERC07AB - IBERIA1CARGO CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERC07AB.
           05  CERC-REC-TYPE        PIC X(2).
           05  CERC-CERTIFICATE-NO        PIC X(12).
           05  CERC-CARGO-REF             PIC X(10).
           05  CERC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERC-REMARKS               PIC X(120).
           05  CERC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERC-EFFECTIVE-DATE        PIC 9(8).
           05  CERC-EFFECTIVE-DATE-R REDEFINES CERC-EFFECTIVE-DATE.
               10  CERC-YYYY  PIC 9(4).
               10  CERC-MM    PIC 99.
               10  CERC-DD    PIC 99.
           05  CERC-QUANTITY              PIC S9(9) COMP.
           05  CERC-EXPIRY-DATE           PIC 9(8).
           05  CERC-EXPIRY-DATE-R REDEFINES CERC-EXPIRY-DATE.
               10  CERC-YYYY  PIC 9(4).
               10  CERC-MM    PIC 99.
               10  CERC-DD    PIC 99.
           05  CERC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERC-TREATY-REF            PIC X(12).
           05  CERC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERC-FILLER          PIC X(27).
