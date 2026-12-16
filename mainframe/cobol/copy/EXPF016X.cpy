      * ==================================================================
      * COPYBOOK : EXPF016X - APAC FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF016X.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(10).
           05  EXPF-BROKER-REF            PIC X(14).
           05  EXPF-LIEN-FLAG             PIC X.
           05  EXPF-TREATY-REF            PIC X(12).
           05  EXPF-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPF-EFFECTIVE-DATE        PIC 9(8).
           05  EXPF-EFFECTIVE-DATE-R REDEFINES EXPF-EFFECTIVE-DATE.
               10  EXPF-YYYY  PIC 9(4).
               10  EXPF-MM    PIC 99.
               10  EXPF-DD    PIC 99.
           05  EXPF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPF-EXPIRY-DATE           PIC 9(8).
           05  EXPF-EXPIRY-DATE-R REDEFINES EXPF-EXPIRY-DATE.
               10  EXPF-YYYY  PIC 9(4).
               10  EXPF-MM    PIC 99.
               10  EXPF-DD    PIC 99.
           05  EXPF-CARGO-CLASS           PIC X(4).
           05  EXPF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPF-CONTACT-EMAIL         PIC X(80).
           05  EXPF-FILLER          PIC X(25).
