      * ==================================================================
      * COPYBOOK : VESO06L1 - AMER1OFFSHORE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESO06L1.
           05  VESO-REC-TYPE        PIC X(2).
           05  VESO-VESSEL-NO             PIC X(12).
           05  VESO-OFFSHORE-REF          PIC X(12).
           05  VESO-CREATED-TS            PIC X(26).
           05  VESO-LIEN-FLAG             PIC X.
           05  VESO-COUNTRY-CODE          PIC X(2).
           05  VESO-LINE-COUNT            PIC S9(9) COMP.
           05  VESO-CARGO-CLASS           PIC X(4).
           05  VESO-PORT-OF-DISCHARGE     PIC X(5).
           05  VESO-CREATED-BY            PIC X(12).
           05  VESO-CONTACT-EMAIL         PIC X(80).
           05  VESO-EXPIRY-DATE           PIC 9(8).
           05  VESO-EXPIRY-DATE-R REDEFINES VESO-EXPIRY-DATE.
               10  VESO-YYYY  PIC 9(4).
               10  VESO-MM    PIC 99.
               10  VESO-DD    PIC 99.
           05  VESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESO-TREATY-REF            PIC X(12).
           05  VESO-SURVEYOR-REF          PIC X(12).
           05  VESO-FILLER          PIC X(29).
