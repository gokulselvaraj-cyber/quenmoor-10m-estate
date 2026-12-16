      * ==================================================================
      * COPYBOOK : SALO02BX - NORDIC OFFSHORE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALO02BX.
           05  SALO-REC-TYPE        PIC X(2).
           05  SALO-SALVAGE-NO            PIC X(12).
           05  SALO-OFFSHORE-REF          PIC X(16).
           05  SALO-PERIL-CODE            PIC X(4).
           05  SALO-EXPIRY-DATE           PIC 9(8).
           05  SALO-EXPIRY-DATE-R REDEFINES SALO-EXPIRY-DATE.
               10  SALO-YYYY  PIC 9(4).
               10  SALO-MM    PIC 99.
               10  SALO-DD    PIC 99.
           05  SALO-APPROVED-FLAG         PIC X.
           05  SALO-VOYAGE-REF            PIC X(16).
           05  SALO-BROKER-REF            PIC X(14).
           05  SALO-CARGO-CLASS           PIC X(4).
           05  SALO-CONTACT-EMAIL         PIC X(80).
           05  SALO-PRIORITY              PIC S9(9) COMP.
           05  SALO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALO-REMARKS               PIC X(120).
           05  SALO-FILLER          PIC X(37).
