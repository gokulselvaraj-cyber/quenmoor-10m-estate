      * ==================================================================
      * COPYBOOK : CERC002B - CARGO CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERC002B.
           05  CERC-REC-TYPE        PIC X(2).
           05  CERC-CERTIFICATE-NO        PIC X(12).
           05  CERC-CARGO-REF             PIC X(10).
           05  CERC-COUNTRY-CODE          PIC X(2).
           05  CERC-PRIORITY              PIC S9(9) COMP.
           05  CERC-CARGO-CLASS           PIC X(4).
           05  CERC-UPDATED-TS            PIC X(26).
           05  CERC-EFFECTIVE-DATE        PIC 9(8).
           05  CERC-EFFECTIVE-DATE-R REDEFINES CERC-EFFECTIVE-DATE.
               10  CERC-YYYY  PIC 9(4).
               10  CERC-MM    PIC 99.
               10  CERC-DD    PIC 99.
           05  CERC-LINE-COUNT            PIC S9(9) COMP.
           05  CERC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERC-CONTACT-EMAIL         PIC X(80).
           05  CERC-CREATED-BY            PIC X(12).
           05  CERC-PORT-OF-DISCHARGE     PIC X(5).
           05  CERC-FILLER          PIC X(27).
