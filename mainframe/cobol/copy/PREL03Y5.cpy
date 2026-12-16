      * ==================================================================
      * COPYBOOK : PREL03Y5 - BALTIC LIABILITY PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREL03Y5.
           05  PREL-REC-TYPE        PIC X(2).
           05  PREL-PREMIUM-NO            PIC X(12).
           05  PREL-LIABILITY-REF         PIC X(12).
           05  PREL-LIEN-FLAG             PIC X.
           05  PREL-BROKER-REF            PIC X(14).
           05  PREL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREL-CONTACT-EMAIL         PIC X(80).
           05  PREL-COUNTRY-CODE          PIC X(2).
           05  PREL-CANCELLED-FLAG        PIC X.
           05  PREL-EXPIRY-DATE           PIC 9(8).
           05  PREL-EXPIRY-DATE-R REDEFINES PREL-EXPIRY-DATE.
               10  PREL-YYYY  PIC 9(4).
               10  PREL-MM    PIC 99.
               10  PREL-DD    PIC 99.
           05  PREL-CARGO-CLASS           PIC X(4).
           05  PREL-PORT-OF-DISCHARGE     PIC X(5).
           05  PREL-INSURED-NAME          PIC X(60).
           05  PREL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREL-FILLER          PIC X(21).
