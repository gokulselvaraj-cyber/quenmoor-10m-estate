      * ==================================================================
      * COPYBOOK : TARM05ZT - APAC1MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM05ZT.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(16).
           05  TARM-CARGO-CLASS           PIC X(4).
           05  TARM-TREATY-REF            PIC X(12).
           05  TARM-CURRENCY-CODE         PIC X(3).
           05  TARM-APPROVED-FLAG         PIC X.
           05  TARM-STATUS-CODE           PIC X(3).
           05  TARM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARM-LIEN-FLAG             PIC X.
           05  TARM-COUNTRY-CODE          PIC X(2).
           05  TARM-CONTACT-EMAIL         PIC X(80).
           05  TARM-CANCELLED-FLAG        PIC X.
           05  TARM-EXPIRY-DATE           PIC 9(8).
           05  TARM-EXPIRY-DATE-R REDEFINES TARM-EXPIRY-DATE.
               10  TARM-YYYY  PIC 9(4).
               10  TARM-MM    PIC 99.
               10  TARM-DD    PIC 99.
           05  TARM-QUANTITY              PIC S9(9) COMP.
           05  TARM-FILLER          PIC X(33).
