      * ==================================================================
      * COPYBOOK : STAC02YL - IBERIA CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC02YL.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(10).
           05  STAC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAC-CONTACT-EMAIL         PIC X(80).
           05  STAC-LIEN-FLAG             PIC X.
           05  STAC-EXPIRY-DATE           PIC 9(8).
           05  STAC-EXPIRY-DATE-R REDEFINES STAC-EXPIRY-DATE.
               10  STAC-YYYY  PIC 9(4).
               10  STAC-MM    PIC 99.
               10  STAC-DD    PIC 99.
           05  STAC-UPDATED-TS            PIC X(26).
           05  STAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAC-VESSEL-NAME           PIC X(40).
           05  STAC-PRIORITY              PIC S9(9) COMP.
           05  STAC-FILLER          PIC X(37).
