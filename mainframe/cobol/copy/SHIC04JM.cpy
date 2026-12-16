      * ==================================================================
      * COPYBOOK : SHIC04JM - LEVANT CARGO SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIC04JM.
           05  SHIC-REC-TYPE        PIC X(2).
           05  SHIC-SHIPMENT-NO           PIC X(12).
           05  SHIC-CARGO-REF             PIC X(10).
           05  SHIC-EFFECTIVE-DATE        PIC 9(8).
           05  SHIC-EFFECTIVE-DATE-R REDEFINES SHIC-EFFECTIVE-DATE.
               10  SHIC-YYYY  PIC 9(4).
               10  SHIC-MM    PIC 99.
               10  SHIC-DD    PIC 99.
           05  SHIC-COUNTRY-CODE          PIC X(2).
           05  SHIC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIC-CONTACT-EMAIL         PIC X(80).
           05  SHIC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIC-UPDATED-TS            PIC X(26).
           05  SHIC-FILLER          PIC X(26).
