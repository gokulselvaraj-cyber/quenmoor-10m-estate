      * ==================================================================
      * COPYBOOK : DOCC00KO - EMEA CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC00KO.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(12).
           05  DOCC-CONTACT-EMAIL         PIC X(80).
           05  DOCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCC-CREATED-BY            PIC X(12).
           05  DOCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCC-CREATED-TS            PIC X(26).
           05  DOCC-EXPIRY-DATE           PIC 9(8).
           05  DOCC-EXPIRY-DATE-R REDEFINES DOCC-EXPIRY-DATE.
               10  DOCC-YYYY  PIC 9(4).
               10  DOCC-MM    PIC 99.
               10  DOCC-DD    PIC 99.
           05  DOCC-FILLER          PIC X(16).
