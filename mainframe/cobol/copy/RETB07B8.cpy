      * ==================================================================
      * COPYBOOK : RETB07B8 - IBERIA1BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB07B8.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(12).
           05  RETB-EXPIRY-DATE           PIC 9(8).
           05  RETB-EXPIRY-DATE-R REDEFINES RETB-EXPIRY-DATE.
               10  RETB-YYYY  PIC 9(4).
               10  RETB-MM    PIC 99.
               10  RETB-DD    PIC 99.
           05  RETB-CREATED-TS            PIC X(26).
           05  RETB-COUNTRY-CODE          PIC X(2).
           05  RETB-CARGO-CLASS           PIC X(4).
           05  RETB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETB-LIEN-FLAG             PIC X.
           05  RETB-LINE-COUNT            PIC S9(9) COMP.
           05  RETB-FILLER          PIC X(36).
