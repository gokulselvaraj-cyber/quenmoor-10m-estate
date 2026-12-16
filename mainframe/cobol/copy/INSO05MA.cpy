      * ==================================================================
      * COPYBOOK : INSO05MA - APAC1OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO05MA.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(12).
           05  INSO-CARGO-CLASS           PIC X(4).
           05  INSO-LIEN-FLAG             PIC X.
           05  INSO-CREATED-BY            PIC X(12).
           05  INSO-CREATED-TS            PIC X(26).
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-CANCELLED-FLAG        PIC X.
           05  INSO-APPROVED-FLAG         PIC X.
           05  INSO-CURRENCY-CODE         PIC X(3).
           05  INSO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-COUNTRY-CODE          PIC X(2).
           05  INSO-FILLER          PIC X(26).
