      * ==================================================================
      * COPYBOOK : CERB075B - NORDIC1BROKER CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERB075B.
           05  CERB-REC-TYPE        PIC X(2).
           05  CERB-CERTIFICATE-NO        PIC X(12).
           05  CERB-BROKER-REF            PIC X(12).
           05  CERB-CARGO-CLASS           PIC X(4).
           05  CERB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERB-PRIORITY              PIC S9(9) COMP.
           05  CERB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERB-EXPIRY-DATE           PIC 9(8).
           05  CERB-EXPIRY-DATE-R REDEFINES CERB-EXPIRY-DATE.
               10  CERB-YYYY  PIC 9(4).
               10  CERB-MM    PIC 99.
               10  CERB-DD    PIC 99.
           05  CERB-CONTACT-EMAIL         PIC X(80).
           05  CERB-REMARKS               PIC X(120).
           05  CERB-FILLER          PIC X(39).
