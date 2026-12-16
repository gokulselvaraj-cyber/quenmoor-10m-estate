      * ==================================================================
      * COPYBOOK : DOCB073O - NORDIC1BROKER DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCB073O.
           05  DOCB-REC-TYPE        PIC X(2).
           05  DOCB-DOCUMENT-NO           PIC X(12).
           05  DOCB-BROKER-REF            PIC X(16).
           05  DOCB-LIEN-FLAG             PIC X.
           05  DOCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCB-CONTACT-EMAIL         PIC X(80).
           05  DOCB-CARGO-CLASS           PIC X(4).
           05  DOCB-SETTLEMENT-DATE       PIC 9(8).
           05  DOCB-SETTLEMENT-DATE-R REDEFINES DOCB-SETTLEMENT-DATE.
               10  DOCB-YYYY  PIC 9(4).
               10  DOCB-MM    PIC 99.
               10  DOCB-DD    PIC 99.
           05  DOCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCB-APPROVED-FLAG         PIC X.
           05  DOCB-REMARKS               PIC X(120).
           05  DOCB-FILLER          PIC X(28).
