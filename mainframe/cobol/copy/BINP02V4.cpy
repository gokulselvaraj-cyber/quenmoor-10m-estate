      * ==================================================================
      * COPYBOOK : BINP02V4 - IBERIA PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP02V4.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(12).
           05  BINP-COUNTRY-CODE          PIC X(2).
           05  BINP-TREATY-REF            PIC X(12).
           05  BINP-LIEN-FLAG             PIC X.
           05  BINP-CARGO-CLASS           PIC X(4).
           05  BINP-CANCELLED-FLAG        PIC X.
           05  BINP-CREATED-TS            PIC X(26).
           05  BINP-CONTACT-EMAIL         PIC X(80).
           05  BINP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINP-FILLER          PIC X(32).
