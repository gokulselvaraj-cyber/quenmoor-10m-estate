      * ==================================================================
      * COPYBOOK : CONO05JO - EMEA1OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO05JO.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(12).
           05  CONO-CONTACT-EMAIL         PIC X(80).
           05  CONO-CREATED-BY            PIC X(12).
           05  CONO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONO-EXPIRY-DATE           PIC 9(8).
           05  CONO-EXPIRY-DATE-R REDEFINES CONO-EXPIRY-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-CANCELLED-FLAG        PIC X.
           05  CONO-CARGO-CLASS           PIC X(4).
           05  CONO-STATUS-CODE           PIC X(3).
           05  CONO-VESSEL-NAME           PIC X(40).
           05  CONO-EFFECTIVE-DATE        PIC 9(8).
           05  CONO-EFFECTIVE-DATE-R REDEFINES CONO-EFFECTIVE-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-FILLER          PIC X(28).
