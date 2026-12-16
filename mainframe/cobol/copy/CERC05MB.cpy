      * ==================================================================
      * COPYBOOK : CERC05MB - APAC1CARGO CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERC05MB.
           05  CERC-REC-TYPE        PIC X(2).
           05  CERC-CERTIFICATE-NO        PIC X(12).
           05  CERC-CARGO-REF             PIC X(12).
           05  CERC-CONTACT-EMAIL         PIC X(80).
           05  CERC-UPDATED-TS            PIC X(26).
           05  CERC-CREATED-BY            PIC X(12).
           05  CERC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERC-PERIL-CODE            PIC X(4).
           05  CERC-COUNTRY-CODE          PIC X(2).
           05  CERC-SETTLEMENT-DATE       PIC 9(8).
           05  CERC-SETTLEMENT-DATE-R REDEFINES CERC-SETTLEMENT-DATE.
               10  CERC-YYYY  PIC 9(4).
               10  CERC-MM    PIC 99.
               10  CERC-DD    PIC 99.
           05  CERC-PRIORITY              PIC S9(9) COMP.
           05  CERC-CARGO-CLASS           PIC X(4).
           05  CERC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERC-PORT-OF-LOADING       PIC X(5).
           05  CERC-FILLER          PIC X(27).
