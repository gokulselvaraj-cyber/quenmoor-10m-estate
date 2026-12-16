      * ==================================================================
      * COPYBOOK : QUOI03XQ - BALTIC INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI03XQ.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(10).
           05  QUOI-COUNTRY-CODE          PIC X(2).
           05  QUOI-SURVEYOR-REF          PIC X(12).
           05  QUOI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOI-LIEN-FLAG             PIC X.
           05  QUOI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOI-CARGO-CLASS           PIC X(4).
           05  QUOI-EXPIRY-DATE           PIC 9(8).
           05  QUOI-EXPIRY-DATE-R REDEFINES QUOI-EXPIRY-DATE.
               10  QUOI-YYYY  PIC 9(4).
               10  QUOI-MM    PIC 99.
               10  QUOI-DD    PIC 99.
           05  QUOI-CURRENCY-CODE         PIC X(3).
           05  QUOI-BROKER-REF            PIC X(14).
           05  QUOI-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOI-CONTACT-EMAIL         PIC X(80).
           05  QUOI-PRIORITY              PIC S9(9) COMP.
           05  QUOI-FILLER          PIC X(30).
