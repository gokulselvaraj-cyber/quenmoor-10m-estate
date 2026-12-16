      * ==================================================================
      * COPYBOOK : AUDS00EK - STORAGE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDS00EK.
           05  AUDS-REC-TYPE        PIC X(2).
           05  AUDS-AUDIT-NO              PIC X(12).
           05  AUDS-STORAGE-REF           PIC X(16).
           05  AUDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDS-UPDATED-TS            PIC X(26).
           05  AUDS-CREATED-BY            PIC X(12).
           05  AUDS-CARGO-CLASS           PIC X(4).
           05  AUDS-BROKER-REF            PIC X(14).
           05  AUDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDS-CONTACT-EMAIL         PIC X(80).
           05  AUDS-CANCELLED-FLAG        PIC X.
           05  AUDS-PERIL-CODE            PIC X(4).
           05  AUDS-LIEN-FLAG             PIC X.
           05  AUDS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDS-FILLER          PIC X(36).
