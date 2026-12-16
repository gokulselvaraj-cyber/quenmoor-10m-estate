      * ==================================================================
      * COPYBOOK : CERC066B - AMER1CARGO CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERC066B.
           05  CERC-REC-TYPE        PIC X(2).
           05  CERC-CERTIFICATE-NO        PIC X(12).
           05  CERC-CARGO-REF             PIC X(12).
           05  CERC-TREATY-REF            PIC X(12).
           05  CERC-BROKER-REF            PIC X(14).
           05  CERC-QUANTITY              PIC S9(9) COMP.
           05  CERC-EFFECTIVE-DATE        PIC 9(8).
           05  CERC-EFFECTIVE-DATE-R REDEFINES CERC-EFFECTIVE-DATE.
               10  CERC-YYYY  PIC 9(4).
               10  CERC-MM    PIC 99.
               10  CERC-DD    PIC 99.
           05  CERC-SETTLEMENT-DATE       PIC 9(8).
           05  CERC-SETTLEMENT-DATE-R REDEFINES CERC-SETTLEMENT-DATE.
               10  CERC-YYYY  PIC 9(4).
               10  CERC-MM    PIC 99.
               10  CERC-DD    PIC 99.
           05  CERC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERC-CREATED-BY            PIC X(12).
           05  CERC-FILLER          PIC X(27).
