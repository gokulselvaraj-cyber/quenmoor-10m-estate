      * ==================================================================
      * COPYBOOK : SLIB03K5 - GULF BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB03K5.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(10).
           05  SLIB-EXPIRY-DATE           PIC 9(8).
           05  SLIB-EXPIRY-DATE-R REDEFINES SLIB-EXPIRY-DATE.
               10  SLIB-YYYY  PIC 9(4).
               10  SLIB-MM    PIC 99.
               10  SLIB-DD    PIC 99.
           05  SLIB-LIEN-FLAG             PIC X.
           05  SLIB-CREATED-BY            PIC X(12).
           05  SLIB-CONTACT-EMAIL         PIC X(80).
           05  SLIB-CREATED-TS            PIC X(26).
           05  SLIB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIB-SURVEYOR-REF          PIC X(12).
           05  SLIB-TREATY-REF            PIC X(12).
           05  SLIB-COUNTRY-CODE          PIC X(2).
           05  SLIB-REMARKS               PIC X(120).
           05  SLIB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIB-FILLER          PIC X(21).
