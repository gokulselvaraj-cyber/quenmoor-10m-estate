      * ==================================================================
      * COPYBOOK : RENH04AH - BALTIC HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH04AH.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(16).
           05  RENH-CARGO-CLASS           PIC X(4).
           05  RENH-SURVEYOR-REF          PIC X(12).
           05  RENH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENH-CONTACT-EMAIL         PIC X(80).
           05  RENH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENH-CANCELLED-FLAG        PIC X.
           05  RENH-EXPIRY-DATE           PIC 9(8).
           05  RENH-EXPIRY-DATE-R REDEFINES RENH-EXPIRY-DATE.
               10  RENH-YYYY  PIC 9(4).
               10  RENH-MM    PIC 99.
               10  RENH-DD    PIC 99.
           05  RENH-BROKER-REF            PIC X(14).
           05  RENH-PORT-OF-LOADING       PIC X(5).
           05  RENH-FILLER          PIC X(33).
