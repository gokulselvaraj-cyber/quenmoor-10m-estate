      * ==================================================================
      * COPYBOOK : ENDR0695 - AMER1REINSURANCE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDR0695.
           05  ENDR-REC-TYPE        PIC X(2).
           05  ENDR-ENDORSEMENT-NO        PIC X(12).
           05  ENDR-REINSURANCE-REF       PIC X(12).
           05  ENDR-TREATY-REF            PIC X(12).
           05  ENDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDR-CARGO-CLASS           PIC X(4).
           05  ENDR-CONTACT-EMAIL         PIC X(80).
           05  ENDR-UPDATED-TS            PIC X(26).
           05  ENDR-CANCELLED-FLAG        PIC X.
           05  ENDR-LIEN-FLAG             PIC X.
           05  ENDR-EFFECTIVE-DATE        PIC 9(8).
           05  ENDR-EFFECTIVE-DATE-R REDEFINES ENDR-EFFECTIVE-DATE.
               10  ENDR-YYYY  PIC 9(4).
               10  ENDR-MM    PIC 99.
               10  ENDR-DD    PIC 99.
           05  ENDR-EXPIRY-DATE           PIC 9(8).
           05  ENDR-EXPIRY-DATE-R REDEFINES ENDR-EXPIRY-DATE.
               10  ENDR-YYYY  PIC 9(4).
               10  ENDR-MM    PIC 99.
               10  ENDR-DD    PIC 99.
           05  ENDR-VOYAGE-REF            PIC X(16).
           05  ENDR-FILLER          PIC X(33).
