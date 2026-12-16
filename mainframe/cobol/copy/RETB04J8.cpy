      * ==================================================================
      * COPYBOOK : RETB04J8 - LEVANT BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB04J8.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(12).
           05  RETB-SETTLEMENT-DATE       PIC 9(8).
           05  RETB-SETTLEMENT-DATE-R REDEFINES RETB-SETTLEMENT-DATE.
               10  RETB-YYYY  PIC 9(4).
               10  RETB-MM    PIC 99.
               10  RETB-DD    PIC 99.
           05  RETB-CONTACT-EMAIL         PIC X(80).
           05  RETB-APPROVED-FLAG         PIC X.
           05  RETB-CREATED-BY            PIC X(12).
           05  RETB-REMARKS               PIC X(120).
           05  RETB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETB-LIEN-FLAG             PIC X.
           05  RETB-LINE-COUNT            PIC S9(9) COMP.
           05  RETB-CARGO-CLASS           PIC X(4).
           05  RETB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETB-FILLER          PIC X(36).
