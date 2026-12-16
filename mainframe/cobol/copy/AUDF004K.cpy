      * ==================================================================
      * COPYBOOK : AUDF004K - FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF004K.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(12).
           05  AUDF-EXPIRY-DATE           PIC 9(8).
           05  AUDF-EXPIRY-DATE-R REDEFINES AUDF-EXPIRY-DATE.
               10  AUDF-YYYY  PIC 9(4).
               10  AUDF-MM    PIC 99.
               10  AUDF-DD    PIC 99.
           05  AUDF-APPROVED-FLAG         PIC X.
           05  AUDF-BROKER-REF            PIC X(14).
           05  AUDF-TREATY-REF            PIC X(12).
           05  AUDF-CARGO-CLASS           PIC X(4).
           05  AUDF-LIEN-FLAG             PIC X.
           05  AUDF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDF-PORT-OF-LOADING       PIC X(5).
           05  AUDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDF-COUNTRY-CODE          PIC X(2).
           05  AUDF-CURRENCY-CODE         PIC X(3).
           05  AUDF-FILLER          PIC X(36).
