      * ==================================================================
      * COPYBOOK : DOCL06YO - NORDIC1LIABILITY DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCL06YO.
           05  DOCL-REC-TYPE        PIC X(2).
           05  DOCL-DOCUMENT-NO           PIC X(12).
           05  DOCL-LIABILITY-REF         PIC X(10).
           05  DOCL-CARGO-CLASS           PIC X(4).
           05  DOCL-SETTLEMENT-DATE       PIC 9(8).
           05  DOCL-SETTLEMENT-DATE-R REDEFINES DOCL-SETTLEMENT-DATE.
               10  DOCL-YYYY  PIC 9(4).
               10  DOCL-MM    PIC 99.
               10  DOCL-DD    PIC 99.
           05  DOCL-CREATED-TS            PIC X(26).
           05  DOCL-SURVEYOR-REF          PIC X(12).
           05  DOCL-REMARKS               PIC X(120).
           05  DOCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCL-BROKER-REF            PIC X(14).
           05  DOCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCL-CREATED-BY            PIC X(12).
           05  DOCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCL-LIEN-FLAG             PIC X.
           05  DOCL-FILLER          PIC X(16).
