      * ==================================================================
      * COPYBOOK : DEPC019X - APAC CARGO DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPC019X.
           05  DEPC-REC-TYPE        PIC X(2).
           05  DEPC-DEPOT-NO              PIC X(12).
           05  DEPC-CARGO-REF             PIC X(16).
           05  DEPC-QUANTITY              PIC S9(9) COMP.
           05  DEPC-EFFECTIVE-DATE        PIC 9(8).
           05  DEPC-EFFECTIVE-DATE-R REDEFINES DEPC-EFFECTIVE-DATE.
               10  DEPC-YYYY  PIC 9(4).
               10  DEPC-MM    PIC 99.
               10  DEPC-DD    PIC 99.
           05  DEPC-VOYAGE-REF            PIC X(16).
           05  DEPC-CARGO-CLASS           PIC X(4).
           05  DEPC-APPROVED-FLAG         PIC X.
           05  DEPC-EXPIRY-DATE           PIC 9(8).
           05  DEPC-EXPIRY-DATE-R REDEFINES DEPC-EXPIRY-DATE.
               10  DEPC-YYYY  PIC 9(4).
               10  DEPC-MM    PIC 99.
               10  DEPC-DD    PIC 99.
           05  DEPC-LIEN-FLAG             PIC X.
           05  DEPC-CONTACT-EMAIL         PIC X(80).
           05  DEPC-CREATED-BY            PIC X(12).
           05  DEPC-SURVEYOR-REF          PIC X(12).
           05  DEPC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPC-FILLER          PIC X(37).
